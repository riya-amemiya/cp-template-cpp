# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Overview

This is a competitive programming template for C++23. The main.cpp file contains commonly used type aliases, macros, constants, and algorithm implementations for AtCoder and similar competitive programming contests.

## Build Commands

Build the project (outputs main.out and submission.cpp):

```bash
ninja
```

Build and run tests:

```bash
ninja tests
for t in tests/*.out; do ./$t; done
python3 tests/test_strip.py
```

## Compiler Configuration

The project uses g++ with C++23 (`-std=c++23`) and `-Wall -O2 -g`. `main.cpp` raises the optimization level with `#pragma GCC optimize("O3")`, which must stay above the includes: below them, GCC stops inlining comparators and lambdas into the standard algorithms. Do not add `#pragma GCC target`. It breaks the implicit constructors of structs whose members have `INLINE` constructors, and AtCoder already compiles with `-march=native`.

## Source Structure

The whole template is one file, `main.cpp`. Its sections appear in this order:

- Header: optimize pragma, includes, `INLINE`
- Type aliases (ll, ld, ull, pii, vi, vl, vpii, vpll, etc.) and constants (INF, LINF, MOD, MOD998, PI, EPS)
- Grid direction arrays (dx4, dy4, dx8, dy8)
- Macros: loops (rep, rep1, rep2, rrep, rrep1, fore), container helpers (all, rall, sz, pb, eb, mp, fi, se), convenience (endl, Sort, Reverse, Unique)
- `debug(...)`: enabled with `-DLOCAL`, supports pair/vector/set/map/multiset/deque
- `chmin`/`chmax`, `fast_sort` (radix sort for integer vectors)
- `FastIn` and `FastOut`: buffered streams that replace `cin` and `cout` through macros, and `fastio()`
- Input helpers (`input<T>()`, `input_vec<T>(n)`, `input_vec2<T>(n,m)`, `INT`, `LL`, `STR`, `CHR`, `DBL`, `VEC`, `VEC2`) and output helpers (`print_vec`, `Yes()`, `No()`, `YES()`, `NO()`)
- `vv(n, m, val)`: 2D vector initializer
- `modint` with `mint` (MOD=1e9+7) and `mint998` (MOD=998244353)
- `math` namespace (Barrett, Montgomery, mul_mod, pow_mod, is_prime/Miller-Rabin, sieve_spf, prime_list, sieve, pollard, factorize, divisors, extgcd, combination, crt, floor_sum, euler_totient, floor_div, ceil_div, euler_totient_table)
- `structure` namespace (BIT, UnionFind, WeightedUnionFind, SegTree, LazySegTree, SparseTable)
- `binary_search` namespace (integer and real binary search)
- Compress, CumulativeSum, CumulativeSum2D, Matrix, RollingHash
- `string_algo` namespace (z_algorithm, kmp_table, kmp_search, suffix_array, lcp_array, manacher)
- `graph` namespace (RadixHeap, dijkstra, bfs, bfs01, warshall_floyd, topological_sort, kruskal, LCA, bellman_ford, scc, MaxFlow, EulerTour, tree_diameter, TwoSat, MinCostFlow)
- `argsort`, `rle`, `rotate90`
- main() function (guarded by `#ifndef TESTING`)

Every public function, struct and macro has an English `///` Doxygen comment with the meaning of its arguments, its complexity and a usage example where the call is not obvious. Keep that up when adding code.

## Tests

Tests are in `tests/` directory with one file per feature area. Each test file includes `main.cpp` with `-DTESTING` flag (which guards the template's `main()` function). Test framework is a minimal assertion-based header (`tests/test_helper.hpp`). `tests/test_strip.py` covers the submission stripper.

## Submission Code

`tools/strip.py` turns a solution into the code to submit, and `ninja` runs it on `main.cpp` to write `submission.cpp`. It works in two stages:

1. `tools/strip.py` walks top-level C++ declarations (including inside namespaces) and keeps only what the solution references. `#ifdef LOCAL` keeps its `#else` branch and `#ifndef TESTING` keeps its body.
2. `tools/minify.py` works on tokens: it removes comments and whitespace, drops unused member functions, inlines macros when that is shorter, removes redundant braces, parentheses and namespaces, and renames identifiers to one or two characters. It only renames identifiers that do not appear in the headers, which it reads with `g++ -E`.

```bash
python3 tools/strip.py                         # main.cpp to stdout
python3 tools/strip.py solution.cpp -o submission.cpp
python3 tools/strip.py snippet.cpp             # a fragment without #include / main goes into main() of main.cpp first
```

The byte counts before and after are printed to stderr.

A local variable in `main.cpp` that shares its name with a top-level declaration (for example `vl`) keeps that declaration alive, so avoid such names.
