"""Token-level minifier for the submission source.

`minify` removes comments and whitespace, inlines macros that are longer than
their uses, drops redundant syntax and shortens identifiers. Every step keeps
the token stream equivalent, so the compiled program does not change.

An identifier is only renamed when it appears nowhere in the included headers.
The headers are read through `g++ -E`. When that fails, the steps that depend on
it are skipped and the result stays valid, only longer.
"""

from __future__ import annotations

import re
import subprocess
from collections import Counter
from dataclasses import dataclass
from itertools import product
from string import ascii_letters, digits


TOKEN_RE = re.compile(
    r"""
    (?P<space>\s+|//[^\n]*|/\*.*?\*/)
  | (?P<string>(?:u8|[uUL])?R"(?P<delim>[^(\s]*)\(.*?\)(?P=delim)"\w*
             | (?:u8|[uUL])?"(?:\\.|[^"\\\n])*"\w*
             | (?:u8|[uUL])?'(?:\\.|[^'\\\n])*'\w*)
  | (?P<number>\.?\d(?:[eEpP][+-]|'\w|[\w.])*)
  | (?P<name>[A-Za-z_]\w*)
  | (?P<op><=>|<<=|>>=|\.\.\.|->\*|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\|
         | [-+*/%&|^]=|\#\#|\.\*|.)
    """,
    re.X | re.S,
)
DIRECTIVE_RE = re.compile(r"[ \t]*#(?:\\\n|/\*.*?\*/|//[^\n]*|[^\n])*", re.S)
DEFINE_RE = re.compile(r"#\s*define\s+(\w+)(\(([^)]*)\))?(.*)", re.S)
NAME_RE = re.compile(r"[A-Za-z_]\w*")
STRING_PREFIXES = {"u8", "u", "U", "L", "R", "u8R", "uR", "UR", "LR"}
OPENERS = {"(": ")", "[": "]", "{": "}"}

# Names with a meaning to the compiler that no header has to mention.
LANGUAGE_NAMES = set(
    """
    alignas alignof and and_eq asm auto bitand bitor bool break case catch char
    char8_t char16_t char32_t class compl concept const consteval constexpr
    constinit const_cast continue co_await co_return co_yield decltype default
    delete do double dynamic_cast else enum explicit export extern false final
    float for friend goto if import inline int long main module mutable
    namespace new noexcept not not_eq nullptr operator or or_eq override private
    protected public register reinterpret_cast requires return short signed
    sizeof static static_assert static_cast struct switch template this
    thread_local throw true try typedef typeid typename typeof union unsigned
    using virtual void volatile wchar_t while xor xor_eq
    get_return_object initial_suspend final_suspend unhandled_exception
    return_void return_value yield_value await_ready await_suspend await_resume
    await_transform
    """.split()
)


@dataclass(eq=False)
class Macro:
    """A `#define` line. `params` is None for an object-like macro."""

    name: str
    params: list[str] | None
    body: list[str]


@dataclass(eq=False)
class Directive:
    """Any other preprocessor line, kept as it is."""

    text: str


Item = str | Macro | Directive


def tokenize(text: str) -> list[str]:
    return [m.group() for m in TOKEN_RE.finditer(text) if m.lastgroup != "space"]


def parse(source: str) -> list[Item]:
    """Splits the source into tokens, macros and other directives."""
    items: list[Item] = []
    i = 0
    line_start = True
    while i < len(source):
        if line_start and (m := DIRECTIVE_RE.match(source, i)):
            items.append(parse_directive(m.group()))
            i = m.end()
            line_start = False
            continue
        m = TOKEN_RE.match(source, i)
        i = m.end()
        if m.lastgroup == "space":
            line_start = line_start or "\n" in m.group()
        else:
            items.append(m.group())
            line_start = False
    return items


def parse_directive(text: str) -> Item:
    text = re.sub(r"\\\n", " ", text)
    if m := DEFINE_RE.match(text.strip()):
        params = m[3] and [p.strip() for p in m[3].split(",")]
        return Macro(m[1], (params or []) if m[2] else None, tokenize(m[4]))
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)
    text = re.sub(r"\s+", " ", text.strip())
    text = re.sub(r"^# ?(include) ?", r"#\1", text)
    text = re.sub(r"^# ?pragma GCC (optimize|target) ?\((.*)\)$", r"#pragma GCC \1\2", text)
    return Directive(text)


def needs_space(a: str, b: str) -> bool:
    """Returns whether `a` and `b` would be read differently without a space."""
    word_a = a[-1].isalnum() or a[-1] in "_\"'"
    if b[0].isalnum() or b[0] == "_":
        return word_a
    if b[0] in "\"'":
        return a in STRING_PREFIXES
    if a[0].isdigit() or (a[0] == "." and len(a) > 1 and a[1].isdigit()):
        return b[0] == "." or (a[-1] in "eEpP" and b[0] in "+-")
    if a[-1] == "/" and b[0] in "/*":
        return True
    return not word_a and TOKEN_RE.match(a + b).group() != a


def render_tokens(tokens: list[str]) -> str:
    out = tokens[:1]
    for a, b in zip(tokens, tokens[1:]):
        out.append(" " + b if needs_space(a, b) else b)
    return "".join(out)


def render(items: list[Item]) -> str:
    lines: list[str] = []
    code: list[str] = []
    for item in [*items, Directive("")]:
        if isinstance(item, str):
            code.append(item)
            continue
        if code:
            lines.append(render_tokens(code))
            code = []
        if isinstance(item, Directive):
            lines.append(item.text)
            continue
        body = render_tokens(item.body)
        if item.params is None:
            lines.append(f"#define {item.name} {body}".rstrip())
        else:
            lines.append(f"#define {item.name}({','.join(item.params)}){body}")
    return "\n".join(lines)


def all_tokens(items: list[Item]) -> list[str]:
    """Returns every token, including those inside macro definitions."""
    out: list[str] = []
    for item in items:
        if isinstance(item, str):
            out.append(item)
        elif isinstance(item, Macro):
            out += [item.name, *(item.params or []), *item.body]
    return out


def macros_of(items: list[Item]) -> dict[str, Macro]:
    return {item.name: item for item in items if isinstance(item, Macro)}


def matching(tokens: list[Item]) -> dict[int, int]:
    """Maps the index of each bracket to the index of its partner."""
    pairs: dict[int, int] = {}
    stack: list[int] = []
    for i, token in enumerate(tokens):
        if not isinstance(token, str):
            continue
        if token in OPENERS:
            stack.append(i)
        elif token in OPENERS.values() and stack:
            pairs[i] = stack.pop()
            pairs[pairs[i]] = i
    return pairs


@dataclass(eq=False)
class Headers:
    """What the included headers contain."""

    names: set[str]
    macros: set[str]
    calls: set[str]  # names called as a member, like `x.name(` or `T::name(`


def preprocess(includes: list[str]) -> str | None:
    """Returns the expanded headers and their macros, or None on failure."""
    try:
        return subprocess.run(
            ["g++", "-std=gnu++23", "-E", "-dD", "-x", "c++", "-"],
            input="\n".join(includes) + "\n",
            check=True,
            capture_output=True,
            text=True,
        ).stdout
    except (OSError, subprocess.CalledProcessError):
        return None


def read_headers(items: list[Item]) -> Headers | None:
    text = preprocess(
        [
            item.text
            for item in items
            if isinstance(item, Directive) and item.text.startswith("#include")
        ]
    )
    if text is None:
        return None
    text = re.sub(r"^# \d+ .*$", "", text, flags=re.M)
    return Headers(
        {t for t in tokenize(text) if NAME_RE.fullmatch(t)},
        set(re.findall(r"^#define (\w+)", text, re.M)),
        set(re.findall(r"(?:\.|->|\w::)\s*(\w+)\s*\(", text.replace("std::", ""))),
    )


def drop_redundant_includes(items: list[Item]) -> list[Item]:
    """Drops standard headers that `bits/stdc++.h` already includes."""
    everything = "#include<bits/stdc++.h>"
    if not any(isinstance(x, Directive) and x.text == everything for x in items):
        return items
    files = set(re.findall(r'^# \d+ "([^"]+)"', preprocess([everything]) or "", re.M))

    def redundant(item: Item) -> bool:
        if not isinstance(item, Directive) or item.text == everything:
            return False
        m = re.fullmatch(r"#include<(.+)>", item.text)
        return bool(m) and any(f.endswith("/" + m[1]) for f in files)

    return [item for item in items if not redundant(item)]


def drop_void_macros(items: list[Item]) -> list[Item]:
    """Drops statements that call a macro defined as `(void)0`."""
    void = {
        name
        for name, macro in macros_of(items).items()
        if macro.params is not None and "".join(macro.body) == "(void)0"
    }
    pairs = matching(items)
    out: list[Item] = []
    i = 0
    while i < len(items):
        if items[i] in void and i + 1 in pairs and out:
            end = pairs[i + 1] + 1
            if end < len(items) and items[end] == ";":
                if out[-1] in (";", "{", "}"):
                    i = end + 1
                    continue
                if out[-1] in (")", "else", "do"):
                    i = end
                    continue
        out.append(items[i])
        i += 1
    return out


def drop_unused_macros(items: list[Item]) -> list[Item]:
    while True:
        count = Counter(all_tokens(items))
        kept = [x for x in items if not isinstance(x, Macro) or count[x.name] > 1]
        if len(kept) == len(items):
            return items
        items = kept


def drop_unused_members(items: list[Item], headers: Headers) -> list[Item]:
    """Drops member functions that neither the source nor a header can call."""
    skipped = {"virtual", "override", "final", "friend", "operator", "using", "="}
    while True:
        count = Counter(all_tokens(items))
        pairs = matching(items)
        for i, name in enumerate(items[:-1]):
            if not isinstance(name, str) or count[name] > 1 or items[i + 1] != "(":
                continue
            if name in LANGUAGE_NAMES | headers.calls or not NAME_RE.fullmatch(name):
                continue
            start = i
            while start > 0 and items[start - 1] not in (";", "{", "}", ":"):
                start -= 1
            body = pairs[i + 1] + 1
            body += items[body] == "const"
            if start == i or items[body] != "{":
                continue
            head = items[start:body]
            if all(isinstance(x, str) and x not in skipped for x in head):
                items = items[:start] + items[pairs[body] + 1 :]
                break
        else:
            return items


def drop_final_return(items: list[Item]) -> list[Item]:
    """Drops `return 0;` at the end of `main`, which is the default."""
    pairs = matching(items)
    for i in range(len(items) - 2):
        if items[i : i + 3] != ["int", "main", "("]:
            continue
        end = pairs.get(pairs.get(i + 2, -2) + 1, 0)
        if items[end - 3 : end] == ["return", "0", ";"] and items[end - 4] in (
            ";",
            "{",
            "}",
        ):
            return items[: end - 3] + items[end:]
    return items


def shorten_keywords(items: list[Item]) -> list[Item]:
    """Rewrites `while(true)` and the `typename` of template parameters."""
    out = list(items)
    for i, token in enumerate(out):
        if token == "while" and out[i + 1 : i + 4] in (
            ["(", "true", ")"],
            ["(", "1", ")"],
        ):
            if out[i + 4 : i + 5] != [";"]:
                out[i : i + 4] = ["for", "(", ";", ";", ")"]
        if token != "template" or out[i + 1 : i + 2] != ["<"]:
            continue
        angle = paren = 0
        for j in range(i + 1, len(out)):
            t = out[j]
            if not isinstance(t, str):
                break
            paren += (t in OPENERS) - (t in OPENERS.values())
            if paren == 0:
                angle += (t == "<") - (t == ">") - 2 * (t == ">>")
            if angle <= 0:
                break
            if t == "typename" and angle == 1 and out[j - 1] in ("<", ","):
                named = NAME_RE.fullmatch(out[j + 1]) is not None
                if not named or out[j + 2] in (",", ">", ">>", "="):
                    out[j] = "class"
    return out


def unwrap_blocks(items: list[Item]) -> list[Item]:
    """Drops the braces around a single statement after if, else or a loop."""
    macros = macros_of(items)

    def top_level(macro: Macro) -> str:
        return re.sub(r"\([^()]*\)", "", re.sub(r"\([^()]*\)", "", " ".join(macro.body)))

    loops = {"if", "for", "while"}
    unsafe = {"case", "default", "do", "try", "catch", "switch", "goto"}
    for name, macro in macros.items():
        if macro.body[:1] == ["for"] and macro.body[-1] == ")":
            loops.add(name)
        elif ";" in top_level(macro) or "if" in macro.body:
            unsafe.add(name)

    out = list(items)
    pairs = matching(out)

    def skip(i: int) -> int:
        """Returns the index of the next token that is still there."""
        while i < len(out) and out[i] == "":
            i += 1
        return i

    def statement_end(i: int) -> int:
        """Returns the index after the statement at i, or -1 if unknown."""
        i = skip(i)
        token = out[i]
        if not isinstance(token, str) or token in unsafe:
            return -1
        if token == "{":
            return skip(pairs[i] + 1)
        if token in loops:
            i += 1 + (out[i + 1] == "constexpr")
            end = statement_end(pairs[i] + 1)
            if token == "if" and end > 0 and out[end] == "else":
                return statement_end(end + 1)
            return end
        while out[i] != ";":
            if not isinstance(out[i], str) or out[i] in unsafe:
                return -1
            if out[i] in OPENERS:
                i = pairs[i]
            elif out[i] in OPENERS.values():
                return -1
            i += 1
        return skip(i + 1)

    def is_body(i: int) -> bool:
        """Returns whether the brace at i follows if, else or a loop."""
        if out[i - 1] == ")":
            head = pairs[i - 1] - 1
            return out[head - (out[head] == "constexpr")] in loops
        return out[i - 1] == "else"

    # From the inside out. Removed tokens become "" so that `pairs` stays valid.
    for i in reversed(range(1, len(out))):
        if out[i] != "{" or not is_body(i):
            continue
        end = pairs[i]
        start = skip(i + 1)
        following = skip(end + 1)
        if start == end:
            out[i], out[end] = ";", ""
        elif (
            out[start] != "{"
            and statement_end(start) == end
            and not ("if" in out[i:end] and out[following : following + 1] == ["else"])
        ):
            out[i] = out[end] = ""
    return [item for item in out if item != ""]


def drop_parentheses(items: list[Item]) -> list[Item]:
    """Drops the parentheses around a lone name or number, as in `(v).size()`."""
    types = {"int", "long", "double", "char", "bool", "unsigned"}
    before = set("( [ { , ; = ? : < <= >= == != + - * / % & | ^ ! ~ << && ||".split())
    after = set(") ] } , ; = ? : < > <= >= == != / % | ^ << >> || . -> [".split())
    out: list[Item] = []
    for i, token in enumerate(items):
        out.append(token)
        if token != ")" or i < 5 or items[i - 2] != "(" or items[i + 1] not in after:
            continue
        name = items[i - 1]
        if not isinstance(name, str) or not re.fullmatch(r"\w+", name):
            continue
        cast = items[i - 5 : i - 2]
        is_operand = items[i - 3] in before or (
            cast[0] == "(" and cast[1] in types and cast[2] == ")"
        )
        if (
            is_operand
            and name not in LANGUAGE_NAMES
            and items[i - 4] not in ("decltype", "operator")
        ):
            out[-3:] = [name]
    return out


def flatten_namespaces(
    items: list[Item], namespaces: dict[str, set[str]], headers: Headers
) -> list[Item]:
    """Removes a namespace when none of its names is used for anything else."""
    for space, declared in namespaces.items():
        if declared & headers.names:
            continue
        pairs = matching(items)
        drop: set[int] = set()
        inside: set[int] = set()
        ok = True
        for i, token in enumerate(items):
            if isinstance(token, Macro):
                tokens = [*token.body, ""]
                ok &= not any(t == space or t in declared for t in tokens)
            if token != space:
                continue
            if items[i - 1] == "namespace" and items[i + 1] == "{":
                end = pairs[i + 1]
                drop |= {i - 1, i, i + 1, end}
                inside |= set(range(i, end))
            elif items[i + 1] == "::" and items[i - 1] != "::":
                drop |= {i, i + 1}
            else:
                ok = False
        for i, token in enumerate(items):
            if token in declared and i not in inside:
                ok &= items[i - 1] == "::" and items[i - 2] == space
        if ok:
            items = [item for i, item in enumerate(items) if i not in drop]
    return items


def split_arguments(tokens: list[str]) -> list[list[str]]:
    args: list[list[str]] = [[]]
    depth = 0
    for token in tokens:
        depth += (token == "(") - (token == ")")
        if token == "," and depth == 0:
            args.append([])
        else:
            args[-1].append(token)
    return args


class CannotInline(Exception):
    pass


def expand(tokens: list[str], macro: Macro, macros: dict[str, Macro]) -> list[str]:
    """Replaces every use of `macro` in `tokens` by its definition."""
    out: list[str] = []
    i = 0
    while i < len(tokens):
        token = tokens[i]
        i += 1
        called = macros.get(token)
        if called is None:
            out.append(token)
            continue
        if called.params is None:
            out += called.body if called is macro else [token]
            continue
        if tokens[i : i + 1] != ["("]:
            if called is macro:
                raise CannotInline
            out.append(token)
            continue
        end = matching(tokens[i:]).get(0)
        if end is None:
            raise CannotInline
        args = [
            expand(arg, macro, macros)
            for arg in split_arguments(tokens[i + 1 : i + end])
        ]
        i += end + 1
        variadic = called.params[-1:] == ["..."]
        fixed = called.params[:-1] if variadic else called.params
        if called is not macro:
            # A comma that an expansion adds must not become a new argument.
            if fixed and any(len(split_arguments(arg)) > 1 for arg in args):
                raise CannotInline
            out += [token, "(", *args[0]]
            for arg in args[1:]:
                out += [",", *arg]
            out.append(")")
            continue
        if not fixed and not variadic:
            args = []
        if len(args) < len(fixed) or (len(args) > len(fixed) and not variadic):
            raise CannotInline
        values = dict(zip(fixed, args))
        rest = args[len(fixed) :]
        values["__VA_ARGS__"] = rest[0] if rest else []
        for arg in rest[1:]:
            values["__VA_ARGS__"] = [*values["__VA_ARGS__"], ",", *arg]
        for part in macro.body:
            out += values.get(part, [part])
    return out


def inline_macro(items: list[Item], name: str) -> list[Item]:
    macros = macros_of(items)
    macro = macros[name]
    if name in macro.body or "__VA_OPT__" in macro.body:
        raise CannotInline
    out: list[Item] = []
    code: list[str] = []
    for item in [*items, Directive("")]:
        if isinstance(item, str):
            code.append(item)
            continue
        out += expand(code, macro, macros)
        code = []
        if isinstance(item, Macro):
            if item is macro:
                continue
            item = Macro(item.name, item.params, expand(item.body, macro, macros))
        out.append(item)
    return out[:-1]


def attribute_names(tokens: list[str]) -> set[str]:
    """Returns the names inside `[[...]]` and `__attribute__((...))`."""
    pairs = matching(tokens)
    names: set[str] = set()
    for i, token in enumerate(tokens[:-1]):
        if (token == "[" == tokens[i + 1]) or token == "__attribute__":
            start = i if token == "[" else i + 1
            names |= set(tokens[start : pairs.get(start, start)])
    return names


def rename(items: list[Item], headers: Headers) -> list[Item]:
    """Gives the shortest names to the most frequent identifiers."""
    tokens = all_tokens(items)
    used = {t for t in tokens if NAME_RE.fullmatch(t)}
    fixed = headers.names | LANGUAGE_NAMES | attribute_names(tokens)
    for item in items:
        if isinstance(item, Macro):
            fixed |= attribute_names(item.body)
        elif isinstance(item, Directive):
            fixed |= set(NAME_RE.findall(item.text))
    count = Counter(t for t in tokens if t in used - fixed and "__" not in t)

    def short_names():
        for c in ascii_letters:
            if c not in used and c not in headers.macros:
                yield c
        for length in (1, 2):
            for c, *rest in product(ascii_letters, *[ascii_letters + digits] * length):
                name = c + "".join(rest)
                if name not in used and name not in fixed:
                    yield name

    names = short_names()
    table: dict[str, str] = {}
    short = next(names)
    for name, _ in count.most_common():
        if len(short) < len(name):
            table[name] = short
            short = next(names)

    def convert(tokens: list[str]) -> list[str]:
        return [table.get(t, t) for t in tokens]

    out: list[Item] = []
    for item in items:
        if isinstance(item, str):
            out.append(table.get(item, item))
        elif isinstance(item, Macro):
            params = item.params and convert(item.params)
            out.append(Macro(table.get(item.name, item.name), params, convert(item.body)))
        else:
            out.append(item)
    return out


def minify(source: str, namespaces: dict[str, set[str]] | None = None) -> str:
    """Returns an equivalent source that is as short as possible.

    `namespaces` maps each namespace that may be removed to the names it
    declares.
    """
    items = drop_unused_macros(drop_void_macros(parse(source)))
    conditional = any(
        isinstance(x, Directive) and not re.match(r"#(include|pragma)", x.text)
        for x in items
    )
    if not conditional:
        items = shorten_keywords(drop_final_return(items))
    pastes = any(isinstance(x, Macro) and {"#", "##"} & set(x.body) for x in items)
    headers = read_headers(items)
    if headers is None:
        return render(unwrap_blocks(items) if not conditional else items) + "\n"
    items = drop_redundant_includes(items)
    if conditional or pastes:
        return render(items) + "\n"
    items = drop_unused_macros(drop_unused_members(items, headers))
    items = flatten_namespaces(items, namespaces or {}, headers)

    def finish(items: list[Item]) -> str:
        return render(rename(drop_parentheses(unwrap_blocks(items)), headers))

    best = finish(items)
    improved = True
    while improved:
        improved = False
        for name in macros_of(items):
            try:
                candidate = inline_macro(items, name)
            except CannotInline:
                continue
            result = finish(candidate)
            if len(result) < len(best):
                items, best, improved = candidate, result, True
    return best + "\n"
