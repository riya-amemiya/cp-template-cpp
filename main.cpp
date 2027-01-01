#pragma GCC optimize("O3")
#include <bits/stdc++.h>
#include <unistd.h>

#include <cassert>
using namespace std;

/// Forces inlining of tiny hot functions even where the optimizer's own limits
/// would stop it (for example inside a huge `main`).
#define INLINE [[gnu::always_inline]] inline

// Type aliases
using ll = long long;              ///< 64-bit signed integer
using ld = long double;            ///< extended precision floating point
using ull = unsigned long long;    ///< 64-bit unsigned integer
using pii = pair<int, int>;        ///< pair of int
using pll = pair<ll, ll>;          ///< pair of ll
using vi = vector<int>;            ///< 1D array of int
using vl = vector<ll>;             ///< 1D array of ll
using vvi = vector<vector<int>>;   ///< 2D array of int
using vvl = vector<vector<ll>>;    ///< 2D array of ll
using vb = vector<bool>;           ///< 1D array of bool
using vvb = vector<vector<bool>>;  ///< 2D array of bool
using vs = vector<string>;         ///< 1D array of string
using vpii = vector<pii>;          ///< 1D array of pii
using vpll = vector<pll>;          ///< 1D array of pll
using vld = vector<ld>;            ///< 1D array of ld
using vull = vector<ull>;          ///< 1D array of ull

// Constants
constexpr int INF = 1e9;           ///< infinity for int (INF + INF fits in int)
constexpr ll LINF = 1e18;          ///< infinity for ll (LINF + LINF fits in ll)
constexpr int MOD = 1e9 + 7;       ///< prime modulus used by `mint`
constexpr int MOD998 = 998244353;  ///< NTT-friendly prime used by `mint998`
constexpr double PI = M_PI;        ///< circle constant
constexpr double EPS = 1e-9;       ///< tolerance: `abs(a - b) < EPS`

/// Row offsets of the 4 neighbors in a grid. Use together with `dy4`.
/// @code
/// rep(d, 4) { int ni = i + dx4[d], nj = j + dy4[d]; }
/// @endcode
constexpr int dx4[] = {0, 1, 0, -1};
/// Column offsets of the 4 neighbors in a grid.
constexpr int dy4[] = {1, 0, -1, 0};
/// Row offsets of the 8 neighbors including diagonals. Use with `dy8`.
constexpr int dx8[] = {0, 1, 1, 1, 0, -1, -1, -1};
/// Column offsets of the 8 neighbors including diagonals.
constexpr int dy8[] = {1, 1, 0, -1, -1, -1, 0, 1};

/// Loop over i = 0, 1, ..., n - 1.
#define rep(i, n) for (int i = 0; i < (int)(n); ++i)
/// Loop over i = 1, 2, ..., n.
#define rep1(i, n) for (int i = 1; i <= (int)(n); ++i)
/// Loop over i = a, a + 1, ..., b - 1.
#define rep2(i, a, b) for (int i = (int)(a); i < (int)(b); ++i)
/// Loop over i = n - 1, n - 2, ..., 0.
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; --i)
/// Loop over i = n, n - 1, ..., 1.
#define rrep1(i, n) for (int i = (int)(n); i >= 1; --i)
/// Loop over every element of a container by reference.
#define fore(i, a) for (auto& i : a)
/// Iterator range of a whole container: `sort(all(v))`.
#define all(v) (v).begin(), (v).end()
/// Reversed iterator range of a whole container: `sort(rall(v))`.
#define rall(v) (v).rbegin(), (v).rend()
/// Container size as a signed int.
#define sz(x) ((int)(x).size())
/// Shorthand for push_back: `v.pb(x)`.
#define pb push_back
/// Shorthand for emplace_back: `g[u].eb(v, cost)`.
#define eb emplace_back
/// Shorthand for make_pair: `mp(a, b)`.
#define mp make_pair
/// Shorthand for the first element of a pair: `p.fi`.
#define fi first
/// Shorthand for the second element of a pair: `p.se`.
#define se second
/// Newline without a flush. Write `cout << flush` in interactive problems.
#define endl '\n'
/// Sorts a container in ascending order. See `fast_sort`.
#define Sort(v) fast_sort(v)
/// Reverses a container in place.
#define Reverse(v) reverse(all(v))
/// Removes adjacent duplicates. Call `Sort(v)` first to remove all duplicates.
#define Unique(v) v.erase(unique(all(v)), v.end())

/// @def debug(...)
/// Prints the expressions and their values to stderr when compiled with
/// `-DLOCAL`, and expands to nothing otherwise. Supports pair, vector, set,
/// map, multiset and deque, nested in any combination.
/// @code
/// debug(x, v);  // [x, v]: 1, [1, 2, 3]
/// @endcode
#ifdef LOCAL
template <typename T, typename U>
ostream& operator<<(ostream& os, const pair<T, U>& p) {
  return os << "(" << p.first << ", " << p.second << ")";
}
template <typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
  os << "[";
  for (int i = 0; i < (int)v.size(); i++) {
    if (i) os << ", ";
    os << v[i];
  }
  return os << "]";
}
template <typename T>
ostream& operator<<(ostream& os, const set<T>& s) {
  os << "{";
  bool first = true;
  for (const auto& x : s) {
    if (!first) os << ", ";
    first = false;
    os << x;
  }
  return os << "}";
}
template <typename K, typename V>
ostream& operator<<(ostream& os, const map<K, V>& m) {
  os << "{";
  bool first = true;
  for (const auto& [k, v] : m) {
    if (!first) os << ", ";
    first = false;
    os << k << ": " << v;
  }
  return os << "}";
}
template <typename T>
ostream& operator<<(ostream& os, const multiset<T>& s) {
  os << "{";
  bool first = true;
  for (const auto& x : s) {
    if (!first) os << ", ";
    first = false;
    os << x;
  }
  return os << "}";
}
template <typename T>
ostream& operator<<(ostream& os, const deque<T>& v) {
  os << "[";
  for (int i = 0; i < (int)v.size(); i++) {
    if (i) os << ", ";
    os << v[i];
  }
  return os << "]";
}
void debug_out() { cerr << '\n'; }
template <typename Head, typename... Tail>
void debug_out(Head H, Tail... T) {
  cerr << " " << H;
  if constexpr (sizeof...(T) > 0) cerr << ",";
  debug_out(T...);
}
#define debug(...) cerr << "[" << #__VA_ARGS__ << "]:", debug_out(__VA_ARGS__)
#else
#define debug(...) (void)0
#endif

/// @brief Updates `a` to `b` when `b` is smaller.
/// @return true when `a` changed.
/// @code
/// if (chmin(dist[u], dist[v] + cost)) que.push(u);
/// @endcode
template <typename T>
INLINE bool chmin(T& a, const T& b) {
  bool r = b < a;
  if constexpr (is_arithmetic_v<T>)
    a = r ? b : a;
  else if (r)
    a = b;
  return r;
}

/// @brief Updates `a` to `b` when `b` is larger.
/// @return true when `a` changed.
template <typename T>
INLINE bool chmax(T& a, const T& b) {
  bool r = a < b;
  if constexpr (is_arithmetic_v<T>)
    a = r ? b : a;
  else if (r)
    a = b;
  return r;
}

/// @brief Sorts a container in ascending order.
///
/// A vector of 32-bit or 64-bit integers with more than 1000 elements goes
/// through an LSD radix sort. Everything else falls back to `std::sort`.
/// @note O(n) for the radix sort, O(n log n) otherwise.
template <typename C>
void fast_sort(C& v) {
  using T = typename C::value_type;
  if constexpr (is_same_v<C, vector<T>> && is_integral_v<T> && sizeof(T) >= 4) {
    if (v.size() > 1000) {
      using U = make_unsigned_t<T>;
      constexpr int W = sizeof(T) * 8, B = 11, K = (W + B - 1) / B;
      auto digit = [](T x, int k) {
        constexpr U sign = is_signed_v<T> ? U(1) << (W - 1) : 0;
        return (U(x) ^ sign) >> (k * B) & ((1 << B) - 1);
      };
      vector<array<int, 1 << B>> cnt(K);
      for (T x : v)
        for (int k = 0; k < K; k++) cnt[k][digit(x, k)]++;
      vector<T> w(v.size());
      for (int k = 0; k < K; k++) {
        auto& c = cnt[k];
        if (c[digit(v[0], k)] == (int)v.size()) continue;
        int pos = 0;
        for (int& x : c) pos += exchange(x, pos);
        for (T x : v) w[c[digit(x, k)]++] = x;
        v.swap(w);
      }
      return;
    }
  }
  sort(all(v));
}

/// @brief Buffered reader that replaces `cin`.
///
/// Numbers, characters and strings are parsed straight from the buffer. Every
/// other use (`getline`, `cin.peek()`, `while (cin >> x)`, `operator>>` for
/// your own types) works as usual because the type derives from `istream`.
/// @note Do not mix with `scanf` or `getchar`.
struct FastIn final : private streambuf, public istream {
  char buf[65544];  // eight zero bytes follow the data and stop every scan

  FastIn() : istream(this) { setg(buf, buf, buf); }

  /// @brief Refills the buffer. Returns as soon as some input is available.
  int underflow() override {
    int n = max<int>(::read(0, buf, sizeof buf - 8), 0);
    memset(buf + n, 0, 8);
    setg(buf, buf, buf + n);
    return n ? (unsigned char)*buf : EOF;
  }

  template <typename T>
    requires(is_arithmetic_v<T> || is_same_v<T, string>)
  FastIn& operator>>(T& x) {
    char* p = gptr();
    auto refill = [&] {
      if (p < egptr()) return false;
      p = buf;
      return underflow() != EOF;
    };
    while ((unsigned char)*p <= ' ') {
      if (p < egptr())
        p++;
      else if (!refill()) {
        (istream&)*this >> x;  // sets eofbit and failbit
        return *this;
      }
    }
    auto word = [&](string& s) {
      do {
        char* l = p;
        while ((unsigned char)*p > ' ') p++;
        s.append(l, p);
      } while (refill());
    };
    if constexpr (is_same_v<T, string>) {
      x.clear();
      word(x);
    } else if constexpr (is_floating_point_v<T>) {
      string s;
      word(s);
      from_chars(s.data(), s.data() + s.size(), x);
    } else if constexpr (sizeof(T) > 1 || is_same_v<T, bool>) {
      bool neg = *p == '-';
      p += neg;
      conditional_t<sizeof(T) <= 8, ull, __uint128_t> v = 0;
      do {
        while (true) {
          ull w;  // eight digits at a time
          memcpy(&w, p, 8);
          w ^= 0x3030303030303030;
          if (((w + 0x0606060606060606) | w) & 0xF0F0F0F0F0F0F0F0) break;
          w = w * 10 + (w >> 8);
          w = (w & 0xFF000000FF) * 0xF424000000064 +
              (w >> 16 & 0xFF000000FF) * 0x271000000001;
          v = v * 100000000 + (w >> 32);
          p += 8;
        }
        for (; (unsigned)(*p - '0') < 10; p++) v = v * 10 + (*p - '0');
      } while (refill());
      x = neg ? -v : v;
    } else
      x = *p++;
    setg(buf, p, egptr());
    return *this;
  }

  /// @brief Applies a manipulator such as `ws`.
  FastIn& operator>>(istream& (*f)(istream&)) {
    f(*this);
    return *this;
  }
};
FastIn fast_in;
#define cin fast_in

/// @brief Buffered writer that replaces `cout`.
///
/// Integers, characters, strings, and floating point numbers in `fixed`
/// notation are formatted straight into the buffer. Manipulators and
/// `operator<<` for your own types work as usual because the type derives from
/// `ostream`. The buffer is written when it is full, on `flush` and at exit.
/// @note Do not mix with `printf` or `puts`.
struct FastOut final : private streambuf, public ostream {
  char buf[65536];

  FastOut() : ostream(this) { setp(buf, buf + sizeof buf); }
  ~FastOut() { sync(); }

  /// @brief Writes the buffer to stdout.
  int sync() override {
    char* p = pbase();
    for (int k; p < pptr() && (k = ::write(1, p, pptr() - p)) > 0;) p += k;
    setp(buf, buf + sizeof buf);
    return 0;
  }

  int overflow(int c) override {
    sync();
    return c == EOF ? 0 : sputc(c);
  }

  /// @brief Writes an integer without leading zeros.
  void put_integer(ull v, bool neg) {
    if (epptr() - pptr() < 32) sync();
    char* p = pptr();
    *p = '-';
    p += neg;
    if (neg) v = -v;
    // Converts v < 10^8 to eight digits at once and drops `skip` of them.
    auto put = [&](ull v, bool head) {
      v = v / 10000 | v % 10000 << 32;
      ull h = (v * 10486 >> 20) & 0x7F0000007F;
      v = h | (v - h * 100) << 16;
      h = (v * 103 >> 10) & 0xF000F000F000F;
      v = h | (v - h * 10) << 8;
      int skip = head ? __builtin_ctzll(v | 1ull << 56) & 56 : 0;
      v = (v | 0x3030303030303030) >> skip;
      memcpy(p, &v, 8);
      p += 8 - skip / 8;
    };
    constexpr ull E = 100000000;
    if (v >= E * E)
      put(v / E / E, true), put(v / E % E, false);
    else if (v >= E)
      put(v / E, true);
    put(v % E, v < E);
    pbump(p - pptr());
  }

  template <typename T>
    requires(is_convertible_v<const T&, string_view> ||
             requires(ostream& o, const T& x) { o.operator<<(x); })
  FastOut& operator<<(const T& x) {
    auto standard = [&] { (ostream&)*this << x; };
    if (width() || (flags() | fixed) != (fixed | dec | skipws))
      standard();
    else if constexpr (is_convertible_v<const T&, string_view>) {
      string_view s(x);
      if ((int)s.size() <= epptr() - pptr()) {
        memcpy(pptr(), s.data(), s.size());
        pbump(s.size());
      } else
        sputn(s.data(), s.size());
    } else if constexpr (is_same_v<T, char>)
      sputc(x);
    else if constexpr (is_integral_v<T> && !is_same_v<T, bool>)
      sizeof(T) > 1 ? put_integer(x, x < 0) : standard();
    else if constexpr (is_floating_point_v<T>) {
      if (flags() & fixed) {
        if (epptr() - pptr() < 8192) sync();
        auto r = to_chars(pptr(), epptr(), x, chars_format::fixed, precision());
        pbump(r.ptr - pptr());
      } else
        standard();
    } else
      standard();
    return *this;
  }

  /// @brief Applies a manipulator such as `flush`.
  FastOut& operator<<(ostream& (*f)(ostream&)) {
    f(*this);
    return *this;
  }
};
FastOut fast_out;
#define cout fast_out

/// @brief Sets the output format: floating point numbers in fixed notation with
/// 20 digits after the decimal point. Call it at the top of `main`.
void fastio() { cout << fixed << setprecision(20); }

/// @brief Reads one value.
/// @code
/// auto n = input<int>();
/// @endcode
template <typename T>
T input() {
  T x;
  cin >> x;
  return x;
}

/// @brief Reads n values.
/// @code
/// auto a = input_vec<ll>(n);
/// @endcode
template <typename T>
vector<T> input_vec(int n) {
  vector<T> v(n);
  for (auto& x : v) cin >> x;
  return v;
}

/// @brief Reads an n x m grid.
/// @code
/// auto g = input_vec2<int>(n, m);
/// @endcode
template <typename T>
vector<vector<T>> input_vec2(int n, int m) {
  vector<vector<T>> v(n, vector<T>(m));
  for (auto& row : v)
    for (auto& x : row) cin >> x;
  return v;
}

/// @brief Reads any number of variables. Used by the macros below.
template <typename... T>
INLINE void input_from_cin(T&... x) {
  (cin >> ... >> x);
}
/// Declares int variables and reads them: `INT(n, m);`
#define INT(...)   \
  int __VA_ARGS__; \
  input_from_cin(__VA_ARGS__)
/// Declares ll variables and reads them: `LL(a, b);`
#define LL(...)   \
  ll __VA_ARGS__; \
  input_from_cin(__VA_ARGS__)
/// Declares string variables and reads them: `STR(s, t);`
#define STR(...)      \
  string __VA_ARGS__; \
  input_from_cin(__VA_ARGS__)
/// Declares char variables and reads them: `CHR(c);`
#define CHR(...)    \
  char __VA_ARGS__; \
  input_from_cin(__VA_ARGS__)
/// Declares double variables and reads them: `DBL(x, y);`
#define DBL(...)      \
  double __VA_ARGS__; \
  input_from_cin(__VA_ARGS__)
/// Declares a vector and reads it: `VEC(ll, a, n);`
#define VEC(type, name, size) \
  vector<type> name(size);    \
  for (auto& _x : name) cin >> _x
/// Declares an h x w grid and reads it: `VEC2(int, g, h, w);`
#define VEC2(type, name, h, w)                   \
  vector<vector<type>> name(h, vector<type>(w)); \
  for (auto& _r : name)                          \
    for (auto& _x : _r) cin >> _x

/// @brief Prints a vector and a newline.
/// @param sep Separator. Use `"\n"` to print one element per line.
template <typename T>
void print_vec(const vector<T>& v, const string& sep = " ") {
  for (int i = 0; i < (int)v.size(); i++) {
    if (i) cout << sep;
    cout << v[i];
  }
  cout << '\n';
}

/// @brief Prints `Yes` when b is true and `No` otherwise.
inline void Yes(bool b = true) { cout << (b ? "Yes" : "No") << '\n'; }
/// @brief Prints `No`.
inline void No() { Yes(false); }
/// @brief Prints `YES` when b is true and `NO` otherwise.
inline void YES(bool b = true) { cout << (b ? "YES" : "NO") << '\n'; }
/// @brief Prints `NO`.
inline void NO() { YES(false); }

/// @brief Builds an n x m vector filled with x.
/// @code
/// auto dp = vv<ll>(n, m, LINF);
/// @endcode
template <typename T>
vector<vector<T>> vv(int n, int m, T x = T()) {
  return vector<vector<T>>(n, vector<T>(m, x));
}

// @begin modint
// @exports modint mint mint998
/// @brief Integer modulo the prime MOD_.
///
/// Supports `+ - * /`, comparison, `cin` and `cout`.
/// @tparam MOD_ Modulus below 2^31.
/// @code
/// mint a = 3, b = 5;
/// mint c = a * b + a.pow(10);
/// @endcode
/// @warning `x` is 32 bits wide. Write `(ll)a.x * k` to multiply it as an
/// ordinary integer.
template <int MOD_>
struct modint {
  static constexpr int MOD = MOD_;
  unsigned x;  ///< representative in [0, MOD)

  INLINE modint(ll v = 0) {
    if ((ull)v >= MOD) {
      v %= MOD;
      if (v < 0) v += MOD;
    }
    x = v;
  }

  INLINE modint operator-() const { return modint() -= *this; }
  INLINE modint& operator+=(const modint& a) {
    x += a.x;
    x = x >= MOD ? x - MOD : x;
    return *this;
  }
  INLINE modint& operator-=(const modint& a) {
    x = x < a.x ? x - a.x + MOD : x - a.x;
    return *this;
  }
  INLINE modint& operator*=(const modint& a) {
    x = (ull)x * a.x % MOD;
    return *this;
  }
  INLINE modint& operator/=(const modint& a) { return *this *= a.inv(); }
  INLINE modint operator+(const modint& a) const { return modint(*this) += a; }
  INLINE modint operator-(const modint& a) const { return modint(*this) -= a; }
  INLINE modint operator*(const modint& a) const { return modint(*this) *= a; }
  INLINE modint operator/(const modint& a) const { return modint(*this) /= a; }

  /// @brief Returns the n-th power (n >= 0) in O(log n).
  modint pow(ll n) const {
    modint ret(1), mul(*this);
    for (; n > 0; n >>= 1) {
      if (n & 1) ret *= mul;
      mul *= mul;
    }
    return ret;
  }

  /// @brief Returns the multiplicative inverse in O(log MOD).
  modint inv() const {
    int a = x, b = MOD, u = 1, v = 0;
    while (b) {
      int t = a / b;
      swap(a -= t * b, b);
      swap(u -= t * v, v);
    }
    return u;
  }

  auto operator<=>(const modint&) const = default;
  template <typename S>
  friend S& operator<<(S& os, const modint& a) {
    os << a.x;
    return os;
  }
  template <typename S>
  friend S& operator>>(S& is, modint& a) {
    ll t = 0;
    is >> t;
    a = t;
    return is;
  }
};
using mint = modint<MOD>;        ///< modint for 10^9 + 7
using mint998 = modint<MOD998>;  ///< modint for 998244353
// @end modint

// @begin math
// @exports Barrett Montgomery mul_mod pow_mod miller_rabin is_prime sieve_spf
// prime_list sieve pollard factorize divisors extgcd combination crt floor_sum
// euler_totient floor_div ceil_div euler_totient_table
/// Number theory.
namespace math {
/// @brief Modular multiplication for a modulus that is only known at run time.
///
/// Computes `a * b % m` with multiplications instead of a 64-bit division.
/// @note Requires 1 <= m < 2^32 and a, b < m.
struct Barrett {
  ull m, im;
  Barrett(ull m_) : m(m_), im(-1ULL / m_ + 1) {}
  INLINE ull mul(ull a, ull b) const {
    a *= b;
    b = (ull)((__uint128_t)a * im >> 64) * m;
    return a - b + (a < b ? m : 0);
  }
};

/// @brief Modular multiplication in Montgomery form for an odd 64-bit modulus.
///
/// `mul(a, b)` returns a * b / 2^64 mod n. `mul(x, r2)` converts x.
/// @note Requires odd n < 2^63.
struct Montgomery {
  ull n, r, r2;
  Montgomery(ull n_) : n(n_), r(n_), r2(-(__uint128_t)n_ % n_) {
    for (int i = 0; i < 5; i++) r *= 2 - n * r;
  }
  INLINE ull mul(ull a, ull b) const {
    __uint128_t t = (__uint128_t)a * b;
    a = (ull)(t >> 64);
    b = (ull)((__uint128_t)((ull)t * r) * n >> 64);
    return a - b + (a < b ? n : 0);
  }
};

/// @brief Returns a * b mod m without overflow.
INLINE ll mul_mod(ll a, ll b, ll m) { return (ll)((__int128)a * b % m); }

/// @brief Returns a^n mod m in [0, m).
///
/// Use it when the modulus is only known at run time. `modint` is faster when
/// the modulus is a compile-time constant.
/// @param a Base. May be negative.
/// @param n Exponent, n >= 0.
/// @param m Modulus, m >= 1.
/// @note O(log n)
template <typename T>
T pow_mod(T a, T n, T m) {
  a %= m;
  if (a < 0) a += m;
  if ((ull)m >> 32) {
    T ret = 1;
    for (; n > 0; n >>= 1) {
      if (n & 1) ret = mul_mod(ret, a, m);
      a = mul_mod(a, a, m);
    }
    return ret;
  }
  Barrett b(m);
  ull ret = 1 % m, x = a;
  for (; n > 0; n >>= 1) {
    if (n & 1) ret = b.mul(ret, x);
    x = b.mul(x, x);
  }
  return ret;
}

/// @brief Deterministic Miller-Rabin test for any 64-bit n. See `is_prime`.
bool miller_rabin(ll n) {
  if (n < 2 || n % 2 == 0) return n == 2;
  Montgomery m(n);
  ull one = m.mul(1, m.r2), minus = n - one;
  int s = __builtin_ctzll(n - 1);
  auto pass = [&](ull a) {
    a %= n;
    if (a == 0) return true;
    ull y = one, x = m.mul(a, m.r2);
    for (ull e = (n - 1) >> s; e; e >>= 1) {
      if (e & 1) y = m.mul(y, x);
      x = m.mul(x, x);
    }
    if (y == one || y == minus) return true;
    for (int i = 1; i < s; i++)
      if ((y = m.mul(y, y)) == minus) return true;
    return false;
  };
  if (n < 4759123141) return pass(2) && pass(7) && pass(61);
  for (ull a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022})
    if (!pass(a)) return false;
  return true;
}

/// @brief Returns whether n is prime. Negative numbers, 0 and 1 are not.
///
/// To test many small numbers, build a table once with `sieve` instead.
/// @note O(log n)
bool is_prime(ll n) { return miller_rabin(n); }

/// @brief Builds the table of smallest prime factors for 0..n.
/// @return spf where spf[x] is the smallest prime factor of x (x >= 2), and
/// spf[0] = spf[1] = 0.
/// @code
/// auto spf = math::sieve_spf(n);
/// for (; x > 1; x /= spf[x]) {}  // visits the prime factors of x
/// @endcode
/// @note O(n log log n). Sieves block by block to stay inside the L2 cache.
vector<int> sieve_spf(int n) {
  constexpr int S = 1 << 16;
  vector<int> spf(n + 1);
  for (int i = 2; i <= n; i++) spf[i] = i % 2 ? i : 2;
  vector<pair<int, int>> base;  // odd prime and its next odd multiple
  for (int i = 3; i <= n / i; i += 2) {
    if (spf[i] != i) continue;
    int j = i * i;
    for (; j < min(S, n + 1); j += 2 * i)
      if (spf[j] == j) spf[j] = i;
    base.emplace_back(i, j);
  }
  // The smallest prime comes last so that it overwrites the others.
  for (int l = S; l <= n; l += S)
    for (auto& [p, j] : base | views::reverse)
      for (; j < min(l + S, n + 1); j += 2 * p) spf[j] = p;
  return spf;
}

/// @brief Returns all primes up to n in ascending order.
/// @note O(n log log n). Sieves block by block to stay inside the L1 cache.
vector<int> prime_list(int n) {
  if (n < 2) return {};
  constexpr int S = 1 << 15;
  int r = sqrt(n), m = (n + 1) / 2, c = 1;
  vector<char> small(r + 1), block(S);
  vector<pair<int, int>> base;
  for (int i = 3; i <= r; i += 2) {
    if (small[i]) continue;
    base.emplace_back(i, i * i / 2);
    for (int j = i * i; j <= r; j += 2 * i) small[j] = 1;
  }
  vector<int> primes((int)(1.26 * n / log(n)) + 30);
  primes[0] = 2;
  // block[i - l] stands for the odd number 2 * i + 1.
  for (int l = 0; l < m; l += S) {
    fill(all(block), 0);
    for (auto& [p, j] : base) {
      int k = j - l;
      for (; k < S; k += p) block[k] = 1;
      j = k + l;
    }
    for (int i = max(l, 1); i < min(l + S, m); i++) {
      primes[c] = 2 * i + 1;
      c += !block[i - l];
    }
  }
  primes.resize(c);
  return primes;
}

/// @brief Returns a table where is_p[x] is 1 when x is prime (0 <= x <= n).
/// @note O(n log log n)
vector<char> sieve(int n) {
  vector<char> is_p(n + 1);
  for (int p : prime_list(n)) is_p[p] = 1;
  return is_p;
}

/// @brief Returns a divisor of a composite n other than 1 and n.
///
/// Pollard's rho with Brent's cycle detection. Used by `factorize`.
/// @note Expected O(n^(1/4)). Never returns when n is prime.
ll pollard(ll n) {
  if (n % 2 == 0) return 2;
  Montgomery m(n);
  for (ull c = 1;; c++) {
    auto f = [&](ull x) {
      x = m.mul(x, x) + c;
      return x >= m.n ? x - m.n : x;
    };
    auto diff = [](ull a, ull b) { return a < b ? b - a : a - b; };
    ull x = 0, y = 2, last = 0, g = 1, q = 1;
    for (int r = 1; g == 1; r *= 2) {
      x = y;
      for (int i = 0; i < r; i++) y = f(y);
      for (int k = 0; k < r && g == 1; k += 128) {
        last = y;
        for (int i = min(128, r - k); i--;) {
          y = f(y);
          q = m.mul(q, diff(x, y));
        }
        g = gcd(q, m.n);
      }
    }
    if (g == m.n) {
      do {
        last = f(last);
        g = gcd(diff(x, last), m.n);
      } while (g == 1);
    }
    if (g != m.n) return g;
  }
}

/// @brief Factorizes n.
/// @return {prime, exponent} pairs in ascending order of the prime. Empty when
/// n <= 1.
/// @code
/// for (auto [p, e] : math::factorize(12)) {}  // (2, 2), (3, 1)
/// @endcode
/// @note Expected O(n^(1/4))
vector<pair<ll, int>> factorize(ll n) {
  vector<ll> ps;
  for (ll p = 2; p < 100 && p * p <= n; p++)
    for (; n % p == 0; n /= p) ps.push_back(p);
  auto rec = [&](auto&& self, ll x) -> void {
    if (x < 2) return;
    if (is_prime(x)) {
      ps.push_back(x);
      return;
    }
    ll d = pollard(x);
    self(self, d);
    self(self, x / d);
  };
  rec(rec, n);
  sort(all(ps));
  vector<pair<ll, int>> res;
  for (ll p : ps) {
    if (res.empty() || res.back().first != p) res.emplace_back(p, 0);
    res.back().second++;
  }
  return res;
}

/// @brief Returns all divisors of n (n >= 1) in ascending order.
/// @note Expected O(n^(1/4) + d log d) where d is the number of divisors.
vector<ll> divisors(ll n) {
  vector<ll> res = {1};
  for (auto [p, e] : factorize(n)) {
    int s = res.size();
    for (int i = 0; i < s * e; i++) res.push_back(res[i] * p);
  }
  sort(all(res));
  return res;
}

/// @brief Extended Euclid: finds x, y with a * x + b * y = gcd(a, b).
/// @param[out] x Coefficient of a.
/// @param[out] y Coefficient of b.
/// @return gcd(a, b)
/// @code
/// ll x, y, g = math::extgcd(a, b, x, y);
/// @endcode
/// @note O(log min(a, b))
ll extgcd(ll a, ll b, ll& x, ll& y) {
  ll u = 0, v = 1;
  x = 1;
  y = 0;
  while (b) {
    ll t = a / b;
    swap(a -= t * b, b);
    swap(x -= t * u, u);
    swap(y -= t * v, v);
  }
  return a;
}

/// @brief Precomputed factorials for binomial coefficients modulo a prime.
/// @code
/// math::combination C(200000);  // or C(n, MOD998)
/// ll c = C(n, k), p = C.perm(n, k);
/// @endcode
/// @note O(n) to build, O(1) per query. Requires n < mod < 2^32.
struct combination {
  vector<ll> fact, ifact;  ///< fact[i] = i!, ifact[i] = 1 / i!
  ll mod;
  Barrett b;
  combination(int n, ll mod_ = MOD)
      : fact(n + 1), ifact(n + 1), mod(mod_), b(mod_) {
    fact[0] = 1;
    for (int i = 1; i <= n; ++i) fact[i] = b.mul(fact[i - 1], i);
    ifact[n] = pow_mod<ll>(fact[n], mod - 2, mod);
    for (int i = n; i >= 1; --i) ifact[i - 1] = b.mul(ifact[i], i);
  }
  /// @brief Returns nCk, or 0 when k < 0 or k > n.
  ll operator()(int n, int k) const {
    if (k < 0 || k > n) return 0;
    return b.mul(b.mul(fact[n], ifact[k]), ifact[n - k]);
  }
  /// @brief Returns nPk, or 0 when k < 0 or k > n.
  ll perm(int n, int k) const {
    if (k < 0 || k > n) return 0;
    return b.mul(fact[n], ifact[n - k]);
  }
};

/// @brief Chinese remainder theorem for two congruences.
///
/// Solves x = r1 (mod m1) and x = r2 (mod m2). The moduli need not be coprime.
/// @return {r, m} when the solutions are x = r (mod m) with m = lcm(m1, m2), or
/// {0, -1} when there is none.
/// @code
/// auto [r, m] = math::crt(2, 3, 3, 5);  // (8, 15)
/// @endcode
/// @note O(log min(m1, m2)). The square of lcm(m1, m2) must fit in ll.
pair<ll, ll> crt(ll r1, ll m1, ll r2, ll m2) {
  ll x, y;
  ll g = extgcd(m1, m2, x, y);
  if ((r2 - r1) % g != 0) return {0, -1};
  ll lcm = m1 / g * m2;
  ll r = (r1 + m1 % lcm * ((r2 - r1) / g % (m2 / g)) % lcm * x % lcm) % lcm;
  if (r < 0) r += lcm;
  return {r, lcm};
}

/// @brief Returns the sum of floor((a * i + b) / m) for i = 0, ..., n - 1.
/// @param n Number of terms, n >= 0.
/// @param m Divisor, m >= 1.
/// @param a Slope, a >= 0.
/// @param b Intercept, b >= 0.
/// @note O(log m)
ll floor_sum(ll n, ll m, ll a, ll b) {
  assert(n >= 0 && m >= 1);
  ll ans = 0;
  while (true) {
    ans += n * (n - 1) / 2 * (a / m) + n * (b / m);
    a %= m;
    b = b % m + a * n;
    if (b < m) return ans;
    n = b / m;
    b %= m;
    swap(a, m);
  }
}

/// @brief Euler's totient: how many of 1..n are coprime to n.
/// @note Expected O(n^(1/4))
ll euler_totient(ll n) {
  for (auto [p, e] : factorize(n)) n -= n / p;
  return n;
}

/// @brief Division rounded towards negative infinity, also for negatives.
ll floor_div(ll a, ll b) {
  ll q = a / b, r = a % b;
  if (r != 0 && ((a < 0) != (b < 0))) q--;
  return q;
}
/// @brief Division rounded towards positive infinity, also for negatives.
ll ceil_div(ll a, ll b) {
  ll q = a / b, r = a % b;
  if (r != 0 && ((a < 0) == (b < 0))) q++;
  return q;
}

/// @brief Builds the table of Euler's totient for 0..n.
/// @note O(n)
vector<ll> euler_totient_table(int n) {
  vector<ll> phi(n + 1);
  vector<int> primes;
  if (n > 0) phi[1] = 1;
  for (int i = 2; i <= n; i++) {
    if (!phi[i]) {
      phi[i] = i - 1;
      primes.push_back(i);
    }
    for (int p : primes) {
      ll j = (ll)p * i;
      if (j > n) break;
      if (i % p == 0) {
        phi[j] = phi[i] * p;
        break;
      }
      phi[j] = phi[i] * (p - 1);
    }
  }
  return phi;
}
}  // namespace math
// @end math

// @begin structure
// @exports BIT UnionFind WeightedUnionFind SegTree LazySegTree SparseTable
/// Data structures. Every index is 0-based and every range is half-open.
namespace structure {
/// @brief Fenwick tree: point add and range sum.
/// @tparam T Number type with `+=`, `-=` and `T(0)`, such as ll or mint.
/// @code
/// structure::BIT<ll> bit(n);
/// bit.add(i, x);
/// ll s = bit.sum(l, r);
/// @endcode
/// @note O(n) to build, O(log n) per operation.
template <typename T>
struct BIT {
  int n;
  vector<T> dat;
  BIT(int n_) : n(n_), dat(n_ + 1, 0) {}

  /// @brief Adds x to element i.
  INLINE void add(int i, T x) {
    for (++i; i <= n; i += i & -i) dat[i] += x;
  }

  /// @brief Returns the sum of [0, i).
  INLINE T sum(int i) const { return sum(0, i); }

  /// @brief Returns the sum of [l, r).
  INLINE T sum(int l, int r) const {
    T ret = 0;
    for (; r > l; r &= r - 1) ret += dat[r];
    for (; l > r; l &= l - 1) ret -= dat[l];
    return ret;
  }

  /// @brief Returns element i.
  T get(int i) const { return sum(i, i + 1); }

  /// @brief Overwrites element i with x.
  void set(int i, T x) { add(i, x - get(i)); }

  /// @brief Returns the smallest i with sum(i + 1) >= x, or n when there is
  /// none. Every element must be non-negative.
  int lower_bound(T x) const {
    if (x <= 0) return 0;
    int i = 0;
    for (int k = bit_floor((unsigned)n); k > 0; k >>= 1) {
      if (i + k <= n && dat[i + k] < x) {
        i += k;
        x -= dat[i];
      }
    }
    return i;
  }
};

/// @brief Disjoint set union.
/// @code
/// structure::UnionFind uf(n);
/// if (uf.unite(u, v)) components--;
/// @endcode
/// @note Amortized O(alpha(n)) per operation.
struct UnionFind {
  vector<int> d;  ///< parent of x, or -(component size) when x is a root
  UnionFind(int n = 0) : d(n, -1) {}

  /// @brief Returns the representative of the component of x.
  INLINE int find(int x) {
    for (int p; (p = d[x]) >= 0; x = p)
      if (d[p] >= 0) p = d[x] = d[p];
    return x;
  }

  /// @brief Merges two components.
  /// @return false when x and y were already connected.
  bool unite(int x, int y) {
    x = find(x);
    y = find(y);
    if (x == y) return false;
    if (d[x] > d[y]) swap(x, y);
    d[x] += d[y];
    d[y] = x;
    return true;
  }

  /// @brief Returns whether x and y are connected.
  bool same(int x, int y) { return find(x) == find(y); }
  /// @brief Returns the number of vertices in the component of x.
  int size(int x) { return -d[find(x)]; }
};

/// @brief Disjoint set union that also keeps differences of potentials.
/// @tparam T Number type of the potential.
/// @code
/// structure::WeightedUnionFind<ll> uf(n);
/// uf.unite(x, y, 3);     // weight(y) - weight(x) = 3
/// ll d = uf.diff(x, y);  // valid only when uf.same(x, y)
/// @endcode
/// @note Amortized O(alpha(n)) per operation.
template <typename T>
struct WeightedUnionFind {
  vector<int> d;  ///< parent of x, or -(component size) when x is a root
  vector<T> w;    ///< potential of x relative to its parent
  WeightedUnionFind(int n = 0) : d(n, -1), w(n, 0) {}

  /// @brief Returns the representative of the component of x.
  int find(int x) {
    if (d[x] < 0) return x;
    int root = find(d[x]);
    w[x] += w[d[x]];
    return d[x] = root;
  }

  /// @brief Returns the potential of x relative to its root.
  T weight(int x) {
    find(x);
    return w[x];
  }

  /// @brief Adds the constraint weight(y) - weight(x) = cost.
  /// @return false when x and y were already connected. The constraint is then
  /// ignored, so compare `diff(x, y)` with cost to find a contradiction.
  bool unite(int x, int y, T cost) {
    cost += weight(x) - weight(y);
    x = find(x);
    y = find(y);
    if (x == y) return false;
    if (d[x] > d[y]) {
      swap(x, y);
      cost = -cost;
    }
    d[x] += d[y];
    d[y] = x;
    w[y] = cost;
    return true;
  }

  /// @brief Returns whether x and y are connected.
  bool same(int x, int y) { return find(x) == find(y); }
  /// @brief Returns the number of vertices in the component of x.
  int size(int x) { return -d[find(x)]; }

  /// @brief Returns weight(y) - weight(x). Requires same(x, y).
  T diff(int x, int y) { return weight(y) - weight(x); }
};

/// @brief Segment tree: point update and range query over a monoid.
///
/// Leave out the template arguments so that the compiler can inline the
/// operation. `SegTree<ll>` also works, but it calls the operation through
/// `std::function`.
/// @tparam T Value type, deduced from the return type of the operation.
/// @tparam F Associative operation T x T -> T.
/// @code
/// structure::SegTree seg(n, LINF, [](ll a, ll b) { return min(a, b); });
/// structure::SegTree sum(a, 0LL, [](ll x, ll y) { return x + y; });
/// seg.update(i, x);
/// ll m = seg.query(l, r);
/// @endcode
/// @note O(n) to build, O(log n) per operation.
template <typename T, typename F = function<T(T, T)>>
struct SegTree {
  int n;
  vector<T> dat;
  T e;
  F f;

  /// @param n_ Number of elements, all set to the identity.
  /// @param e_ Identity: f(e_, x) == f(x, e_) == x.
  /// @param f_ Associative operation.
  SegTree(int n_, T e_, F f_)
      : n(bit_ceil((unsigned)n_)), dat(2 * n, e_), e(e_), f(f_) {}

  /// @param v Initial values.
  /// @param e_ Identity: f(e_, x) == f(x, e_) == x.
  /// @param f_ Associative operation.
  SegTree(const vector<T>& v, T e_, F f_) : SegTree((int)v.size(), e_, f_) {
    copy(all(v), dat.begin() + n);
    for (int i = n - 1; i >= 1; i--) dat[i] = f(dat[i << 1], dat[i << 1 | 1]);
  }

  /// @brief Overwrites element k with a.
  INLINE void update(int k, T a) {
    k += n;
    dat[k] = a;
    for (k >>= 1; k; k >>= 1) dat[k] = f(dat[k << 1], dat[k << 1 | 1]);
  }

  /// @brief Returns element k.
  T get(int k) const { return dat[k + n]; }

  /// @brief Returns the product of [a, b), or the identity when a == b.
  INLINE T query(int a, int b) const {
    T lo = e, hi = e;
    for (a += n, b += n; a < b; a >>= 1, b >>= 1) {
      if (a & 1) lo = f(lo, dat[a++]);
      if (b & 1) hi = f(dat[--b], hi);
    }
    return f(lo, hi);
  }
};
template <typename E, typename F>
SegTree(int, E, F) -> SegTree<decay_t<invoke_result_t<F, E, E>>, F>;
template <typename T, typename E, typename F>
SegTree(vector<T>, E, F) -> SegTree<T, F>;

/// @brief Segment tree with lazy propagation: range update and range query.
///
/// Leave out the template arguments so that the compiler can inline the three
/// operations. `LazySegTree<ll, ll>` also works, but it calls them through
/// `std::function`.
/// @tparam T Value type, deduced from the return type of f_.
/// @tparam U Operator type, deduced from the return type of h_. Needs `==`.
/// @code
/// // Range add, range minimum.
/// structure::LazySegTree seg(
///     n, LINF, 0LL, [](ll a, ll b) { return min(a, b); },
///     [](ll a, ll u) { return a + u; }, [](ll u, ll v) { return u + v; });
/// seg.update(l, r, x);
/// ll m = seg.query(l, r);
/// @endcode
/// @note O(n) to build, O(log n) per operation.
template <typename T, typename U, typename F = function<T(T, T)>,
          typename G = function<T(T, U)>, typename H = function<U(U, U)>>
struct LazySegTree {
  int n, size, log;
  vector<T> dat;
  vector<U> laz;
  T e;
  U id;
  F f;
  G g;
  H h;

  /// @param n_ Number of elements, all set to e_.
  /// @param e_ Identity of f_.
  /// @param id_ Operator that changes nothing.
  /// @param f_ T x T -> T, combines two values.
  /// @param g_ T x U -> T, applies an operator to the value of a whole node. A
  /// range sum with range add therefore needs the length of the node inside T.
  /// @param h_ U x U -> U, h_(u, v) is the operator that applies u and then v.
  LazySegTree(int n_, T e_, U id_, F f_, G g_, H h_)
      : n(n_),
        size(bit_ceil((unsigned)n_)),
        log(__lg(size)),
        dat(2 * size, e_),
        laz(size, id_),
        e(e_),
        id(id_),
        f(f_),
        g(g_),
        h(h_) {}

  /// @brief Recomputes node k from its two children.
  void update_node(int k) { dat[k] = f(dat[k << 1], dat[k << 1 | 1]); }

  /// @brief Applies x to node k and records it for the children.
  void all_apply(int k, U x) {
    dat[k] = g(dat[k], x);
    if (k < size) laz[k] = h(laz[k], x);
  }

  /// @brief Passes the recorded operator of node k on to its children.
  void push(int k) {
    if (laz[k] == id) return;
    all_apply(k << 1, laz[k]);
    all_apply(k << 1 | 1, laz[k]);
    laz[k] = id;
  }

  /// @brief Pushes every node that contains a border of [a, b) inside it.
  void push_borders(int a, int b) {
    for (int i = log, x = __builtin_ctz(a), y = __builtin_ctz(b); i; i--) {
      if (i > x) push(a >> i);
      if (i > y) push((b - 1) >> i);
    }
  }

  /// @brief Applies the operator x to every element of [a, b).
  void update(int a, int b, U x) {
    if (a == b) return;
    a += size;
    b += size;
    push_borders(a, b);
    for (int l = a, r = b; l < r; l >>= 1, r >>= 1) {
      if (l & 1) all_apply(l++, x);
      if (r & 1) all_apply(--r, x);
    }
    for (int i = 1, x = __builtin_ctz(a), y = __builtin_ctz(b); i <= log; i++) {
      if (i > x) update_node(a >> i);
      if (i > y) update_node((b - 1) >> i);
    }
  }

  /// @brief Returns the product of [a, b), or the identity when a == b.
  T query(int a, int b) {
    if (a == b) return e;
    a += size;
    b += size;
    push_borders(a, b);
    T lo = e, hi = e;
    for (; a < b; a >>= 1, b >>= 1) {
      if (a & 1) lo = f(lo, dat[a++]);
      if (b & 1) hi = f(dat[--b], hi);
    }
    return f(lo, hi);
  }
};
template <typename E, typename I, typename F, typename G, typename H>
LazySegTree(int, E, I, F, G, H)
    -> LazySegTree<decay_t<invoke_result_t<F, E, E>>,
                   decay_t<invoke_result_t<H, I, I>>, F, G, H>;

/// @brief Sparse table: range query on a fixed array.
/// @tparam T Value type.
/// @tparam F Associative and idempotent operation such as min, max or gcd. Sums
/// do not work because a query reads overlapping ranges.
/// @code
/// structure::SparseTable st(a, [](ll x, ll y) { return min(x, y); });
/// ll m = st.query(l, r);
/// @endcode
/// @note O(n log n) to build, O(1) per query.
template <typename T, typename F = function<T(T, T)>>
struct SparseTable {
  vector<vector<T>> table;
  F op;

  SparseTable() = default;
  SparseTable(const vector<T>& v, const F& op_) : op(op_) { build(v); }

  /// @brief Rebuilds the table for v.
  void build(const vector<T>& v) {
    table = {v};
    for (int k = 1; 2 * k <= (int)v.size(); k *= 2) {
      auto& t = table.back();
      vector<T> s(t.size() - k);
      for (int i = 0; i < (int)s.size(); i++) s[i] = op(t[i], t[i + k]);
      table.push_back(move(s));
    }
  }

  /// @brief Returns the product of [l, r). Requires l < r.
  INLINE T query(int l, int r) const {
    int k = __lg(r - l);
    return op(table[k][l], table[k][r - (1 << k)]);
  }
};
}  // namespace structure
// @end structure

// @begin binary_search
// @exports binary_search_left binary_search_right binary_search_real
/// Binary search over a monotone predicate.
namespace binary_search {
/// @brief Finds the boundary of `f` and returns the value on its true side.
/// @param ok A value with f(ok) == true.
/// @param ng A value with f(ng) == false. May be larger or smaller than ok.
/// @param f Predicate ll -> bool, monotone between ok and ng.
/// @code
/// // Smallest x with x * x >= 50.
/// ll x = binary_search::binary_search_left(
///     100, 0, [](ll x) { return x * x >= 50; });  // 8
/// @endcode
/// @note O(log |ok - ng|) calls of f.
template <typename F>
ll binary_search_left(ll ok, ll ng, const F& f) {
  while (abs(ok - ng) > 1) {
    ll mid = (ok + ng) / 2;
    if (f(mid))
      ok = mid;
    else
      ng = mid;
  }
  return ok;
}

/// @brief Finds the boundary of `f` and returns the value on its false side.
/// @param ng A value with f(ng) == true.
/// @param ok A value with f(ok) == false. May be larger or smaller than ng.
/// @param f Predicate ll -> bool, monotone between ng and ok.
/// @note O(log |ok - ng|) calls of f.
template <typename F>
ll binary_search_right(ll ng, ll ok, const F& f) {
  while (abs(ok - ng) > 1) {
    ll mid = (ok + ng) / 2;
    if (f(mid))
      ng = mid;
    else
      ok = mid;
  }
  return ok;
}

/// @brief Finds the real number where `f` turns from false to true.
/// @param left A value with f(left) == false.
/// @param right A value with f(right) == true.
/// @param f Predicate double -> bool, monotone on [left, right].
/// @param iter Number of halvings.
template <typename F>
double binary_search_real(double left, double right, const F& f,
                          int iter = 100) {
  for (int i = 0; i < iter; i++) {
    double mid = (left + right) / 2;
    if (f(mid))
      right = mid;
    else
      left = mid;
  }
  return right;
}
}  // namespace binary_search
// @end binary_search

// @begin Compress
/// @brief Coordinate compression: maps values to 0, 1, 2, ... in order.
/// @code
/// Compress<ll> comp(a);  // or comp.add(x) for each value
/// comp.build();          // required before any query
/// int i = comp.get(x);   // index of x
/// ll v = comp[i];        // value of index i
/// @endcode
/// @note O(n log n) to build, O(log n) per `get`.
template <typename T>
struct Compress {
  vector<T> xs;
  Compress() = default;
  Compress(const vector<T>& v) { add(v); }

  /// @brief Registers one value.
  void add(const T& x) { xs.push_back(x); }
  /// @brief Registers every value of v.
  void add(const vector<T>& v) { xs.insert(xs.end(), all(v)); }

  /// @brief Sorts the registered values and removes duplicates.
  void build() {
    fast_sort(xs);
    xs.erase(unique(all(xs)), xs.end());
  }

  /// @brief Returns how many registered values are smaller than x, which is the
  /// index of x when x is registered.
  INLINE int get(const T& x) const {
    const T* p = xs.data();
    for (int n = xs.size(); n > 0;) {
      int h = (n + 1) / 2;
      p += p[h - 1] < x ? h : 0;
      n -= h;
    }
    return p - xs.data();
  }
  /// @brief Returns the number of distinct values.
  int size() const { return xs.size(); }
  /// @brief Returns the value of index i.
  const T& operator[](int i) const { return xs[i]; }
};
// @end Compress

// @begin CumulativeSum
// @exports CumulativeSum CumulativeSum2D
/// @brief Prefix sums of a fixed array.
/// @code
/// CumulativeSum<ll> cs(n);
/// rep(i, n) cs.add(i, a[i]);
/// cs.build();  // required before any query
/// ll s = cs.sum(l, r);
/// @endcode
/// @note O(n) to build, O(1) per query.
template <typename T>
struct CumulativeSum {
  vector<T> dat;
  bool built = false;
  CumulativeSum(int n) : dat(n + 1, 0) {}

  /// @brief Adds x to element i. Call it before `build`.
  void add(int i, T x) { dat[i + 1] += x; }

  /// @brief Computes the prefix sums. Call it exactly once.
  void build() {
    for (int i = 0; i < (int)dat.size() - 1; i++) dat[i + 1] += dat[i];
    built = true;
  }

  /// @brief Returns the sum of [l, r).
  T sum(int l, int r) const {
    assert(built);
    return dat[r] - dat[l];
  }
};

/// @brief Prefix sums of a fixed grid.
/// @code
/// CumulativeSum2D<ll> cs(h, w);
/// rep(i, h) rep(j, w) cs.add(i, j, a[i][j]);
/// cs.build();  // required before any query
/// ll s = cs.sum(i1, j1, i2, j2);
/// @endcode
/// @note O(hw) to build, O(1) per query.
template <typename T>
struct CumulativeSum2D {
  int w;          ///< row stride of dat
  vector<T> dat;  ///< (h + 1) x (w + 1) table in row-major order
  bool built = false;
  CumulativeSum2D(int h, int w_) : w(w_ + 1), dat((h + 1) * w, 0) {}

  /// @brief Adds x to cell (i, j). Call it before `build`.
  void add(int i, int j, T x) { dat[(i + 1) * w + j + 1] += x; }

  /// @brief Computes the prefix sums. Call it exactly once.
  void build() {
    for (int i = w; i < (int)dat.size(); i += w) {
      T row = 0;
      for (int j = 1; j < w; j++) {
        row += dat[i + j];
        dat[i + j] = dat[i + j - w] + row;
      }
    }
    built = true;
  }

  /// @brief Returns the sum of rows [i1, i2) and columns [j1, j2).
  T sum(int i1, int j1, int i2, int j2) const {
    assert(built);
    i1 *= w;
    i2 *= w;
    return dat[i2 + j2] - dat[i1 + j2] - dat[i2 + j1] + dat[i1 + j1];
  }
};
// @end CumulativeSum

// @begin Matrix
/// @brief Dense matrix with multiplication and power.
/// @tparam T Element type. `modint` gets a dedicated kernel that delays the
/// reduction and vectorizes.
/// @code
/// Matrix<mint> A({{1, 1}, {1, 0}});
/// mint fib = A.pow(n)[0][1];
/// @endcode
template <typename T>
struct Matrix {
  int n, m;
  vector<vector<T>> a;
  /// @brief Builds an n_ x m_ matrix filled with val.
  Matrix(int n_, int m_, T val = 0) : n(n_), m(m_), a(n_, vector<T>(m_, val)) {}
  /// @brief Builds a matrix from a non-empty 2D vector.
  Matrix(const vector<vector<T>>& a_) : n(a_.size()), m(a_[0].size()), a(a_) {}

  vector<T>& operator[](int i) { return a[i]; }
  const vector<T>& operator[](int i) const { return a[i]; }

  /// @brief Returns the n x n identity matrix.
  static Matrix E(int n) {
    Matrix res(n, n);
    for (int i = 0; i < n; i++) res[i][i] = 1;
    return res;
  }

  /// @brief Matrix product. Requires m == B.n.
  /// @note O(n * m * B.m)
  Matrix operator*(const Matrix& B) const {
    assert(m == B.n);
    Matrix C(n, B.m);
    if constexpr (requires { T::MOD; }) {
      // Number of products that fit in 64 bits on top of a reduced value.
      constexpr ull Q = T::MOD - 1,
                    L = min((-1ULL - Q) / max(Q * Q, 1ULL), 64ULL);
      vector<ull> row(B.m);
      for (int i = 0; i < n; i++) {
        fill(all(row), 0);
        for (int k = 0; k < m; k++) {
          ull x = a[i][k].x;
          auto b = B.a[k].data();
          for (int j = 0; j < B.m; j++) row[j] += x * b[j].x;
          if (k % L == L - 1)
            for (ull& y : row) y %= T::MOD;
        }
        for (int j = 0; j < B.m; j++) C.a[i][j] = row[j] % T::MOD;
      }
    } else {
      for (int i = 0; i < n; i++)
        for (int k = 0; k < m; k++) {
          T x = a[i][k];
          auto b = B.a[k].data();
          auto c = C.a[i].data();
          for (int j = 0; j < B.m; j++) c[j] += x * b[j];
        }
    }
    return C;
  }

  /// @brief Returns the matrix to the power of exp (exp >= 0). Requires n == m.
  /// @note O(n^3 log exp)
  Matrix pow(ll exp) const {
    assert(n == m);
    Matrix ret = E(n), base = *this;
    while (exp > 0) {
      if (exp & 1) ret = ret * base;
      if (exp >>= 1) base = base * base;
    }
    return ret;
  }
};
// @end Matrix

// @begin RollingHash
/// @brief Rolling hash modulo the Mersenne prime 2^61 - 1.
/// @code
/// RollingHash h(s);
/// if (h.match(l1, r1, l2, r2)) {}  // s[l1, r1) == s[l2, r2)
/// @endcode
/// @warning All instances share one power table, so every instance alive at the
/// same time must use the same base.
/// @note O(n) to build, O(1) per query.
struct RollingHash {
  static const uint64_t mod = (1ull << 61ull) - 1;
  static vector<uint64_t> power;
  vector<uint64_t> hash;
  const uint64_t base;

  /// @brief Returns a * b modulo 2^61 - 1.
  INLINE static uint64_t multiply(uint64_t a, uint64_t b) {
    __uint128_t t = (__uint128_t)a * b;
    return calc_mod((uint64_t)(t >> 61) + (uint64_t)(t & mod));
  }

  /// @brief Returns x modulo 2^61 - 1.
  INLINE static uint64_t calc_mod(uint64_t x) {
    x = (x >> 61) + (x & mod);
    return x >= mod ? x - mod : x;
  }

  RollingHash(const string& s, uint64_t base_ = 10007) : base(calc_mod(base_)) {
    int n = s.size();
    hash.resize(n + 1);
    if (power.empty() || power[1] != base) power = {1, base};
    while ((int)power.size() <= n)
      power.push_back(multiply(power.back(), base));
    for (int i = 0; i < n; i++)
      hash[i + 1] = calc_mod(multiply(hash[i], base) + s[i]);
  }

  /// @brief Returns the hash of s[l, r).
  INLINE uint64_t get(int l, int r) const {
    return calc_mod(mod + hash[r] - multiply(hash[l], power[r - l]));
  }

  /// @brief Returns whether s[l1, r1) == s[l2, r2).
  bool match(int l1, int r1, int l2, int r2) const {
    return get(l1, r1) == get(l2, r2);
  }

  /// @brief Returns the hash of the concatenation of two strings.
  /// @param h2len Length of the second string.
  static uint64_t connect(uint64_t h1, uint64_t h2, int h2len) {
    return calc_mod(multiply(h1, power[h2len]) + h2);
  }
};
vector<uint64_t> RollingHash::power;
// @end RollingHash

// @begin string_algo
// @exports z_algorithm kmp_table kmp_search sa_is suffix_array lcp_array
// manacher
/// String algorithms.
namespace string_algo {
/// @brief Z-algorithm.
/// @return z where z[i] is the length of the longest common prefix of s and
/// s[i..]. z[0] is the length of s.
/// @note O(n). Requires a non-empty s.
vector<int> z_algorithm(const string& s) {
  int n = s.size();
  vector<int> z(n);
  for (int i = 1, j = 0; i < n; i++) {
    int k = max(0, min(j + z[j] - i, z[i - j]));
    while (i + k < n && s[k] == s[i + k]) k++;
    z[i] = k;
    if (j + z[j] < i + k) j = i;
  }
  z[0] = n;
  return z;
}

/// @brief KMP failure function.
/// @return pi where pi[i] is the length of the longest proper prefix of
/// s[0..i] that is also its suffix.
/// @note O(n)
vector<int> kmp_table(const string& s) {
  int n = s.size();
  vector<int> pi(n, 0);
  for (int i = 1; i < n; i++) {
    int j = pi[i - 1];
    while (j > 0 && s[i] != s[j]) j = pi[j - 1];
    if (s[i] == s[j]) j++;
    pi[i] = j;
  }
  return pi;
}

/// @brief Returns every position where pattern occurs in text, including
/// overlapping ones, in ascending order.
/// @note O(|text| + |pattern|). An empty pattern matches every position.
vector<int> kmp_search(const string& text, const string& pattern) {
  if (pattern.empty()) {
    vector<int> res((int)text.size() + 1);
    iota(all(res), 0);
    return res;
  }
  auto pi = kmp_table(pattern);
  vector<int> res;
  int j = 0;
  int m = (int)pattern.size();
  for (int i = 0; i < (int)text.size(); i++) {
    while (j > 0 && text[i] != pattern[j]) j = pi[j - 1];
    if (text[i] == pattern[j]) j++;
    if (j == m) {
      res.push_back(i - m + 1);
      j = pi[j - 1];
    }
  }
  return res;
}

/// @brief Suffix array of an integer sequence by induced sorting (SA-IS).
/// @param s Sequence with 0 <= s[i] <= upper.
/// @note O(n + upper)
vector<int> sa_is(const vector<int>& s, int upper) {
  int n = s.size();
  if (n < 2) return vector<int>(n);
  vector<int> sa(n), lms, id(n, -1), head(upper + 2), tail(upper + 1);
  vector<char> small(n);  // whether suffix i is smaller than suffix i + 1
  for (int i = n - 2; i >= 0; i--)
    small[i] = s[i] == s[i + 1] ? small[i + 1] : s[i] < s[i + 1];
  for (int i = 0; i < n; i++) (small[i] ? head[s[i] + 1] : tail[s[i]])++;
  for (int i = 0; i <= upper; i++) {
    tail[i] += head[i];
    head[i + 1] += tail[i];
  }
  auto induce = [&] {
    fill(all(sa), -1);
    auto p = tail;
    for (int i : lms) sa[p[s[i]]++] = i;
    p = head;
    sa[p[s[n - 1]]++] = n - 1;
    for (int i = 0; i < n; i++) {
      int j = sa[i] - 1;
      if (j >= 0 && !small[j]) sa[p[s[j]]++] = j;
    }
    p = head;
    for (int i = n - 1; i >= 0; i--) {
      int j = sa[i] - 1;
      if (j >= 0 && small[j]) sa[--p[s[j] + 1]] = j;
    }
  };
  for (int i = 1; i < n; i++) {
    if (small[i - 1] || !small[i]) continue;
    id[i] = lms.size();
    lms.push_back(i);
  }
  induce();
  int m = lms.size();
  if (m == 0) return sa;
  auto block_end = [&](int i) { return id[i] + 1 < m ? lms[id[i] + 1] : n; };
  vector<int> t(m);
  int last = -1, kind = 0;
  for (int i : sa) {
    if (id[i] < 0) continue;
    if (last >= 0) {
      int a = last, b = i, e = block_end(a);
      bool same = e - a == block_end(b) - b;
      while (same && a < e && s[a] == s[b]) a++, b++;
      kind += !same || max(a, b) == n || s[a] != s[b];
    }
    t[id[i]] = kind;
    last = i;
  }
  vector<int> order = sa_is(t, kind);
  for (int& i : order) i = lms[i];
  lms = order;
  induce();
  return sa;
}

/// @brief Suffix array.
/// @return sa where s[sa[0]..] < s[sa[1]..] < ... in lexicographic order.
/// @note O(n)
vector<int> suffix_array(const string& s) {
  vector<int> t(s.size());
  for (int i = 0; i < (int)s.size(); i++) t[i] = (unsigned char)s[i];
  return sa_is(t, 255);
}

/// @brief LCP array by Kasai's algorithm.
/// @param sa Suffix array of s.
/// @return lcp of length n - 1 where lcp[i] is the length of the longest common
/// prefix of s[sa[i]..] and s[sa[i + 1]..].
/// @note O(n). Requires a non-empty s.
vector<int> lcp_array(const string& s, const vector<int>& sa) {
  int n = s.size();
  vector<int> rank_(n), lcp(n - 1);
  for (int i = 0; i < n; i++) rank_[sa[i]] = i;
  int h = 0;
  for (int i = 0; i < n; i++) {
    if (rank_[i] > 0) {
      int j = sa[rank_[i] - 1];
      while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
      lcp[rank_[i] - 1] = h;
      if (h > 0) h--;
    } else {
      h = 0;
    }
  }
  return lcp;
}

/// @brief Palindrome radii by Manacher's algorithm.
///
/// Works on t = "#s[0]#s[1]#...#" of length 2n + 1. t[2i + 1] is s[i], and
/// t[2i] is the gap before s[i].
/// @return r where r[i] is the length of the longest palindrome of s centered
/// at t[i].
/// @note O(n)
vector<int> manacher(const string& s) {
  int n = (int)s.size();
  string t;
  t.reserve(2 * n + 1);
  for (int i = 0; i < n; i++) {
    t.push_back('#');
    t.push_back(s[i]);
  }
  t.push_back('#');
  int m = (int)t.size();
  vector<int> r(m);
  int c = 0, right = 0;
  for (int i = 0; i < m; i++) {
    int mirror = 2 * c - i;
    if (i < right) r[i] = min(right - i, r[mirror]);
    while (i - r[i] - 1 >= 0 && i + r[i] + 1 < m &&
           t[i - r[i] - 1] == t[i + r[i] + 1])
      r[i]++;
    if (i + r[i] > right) {
      c = i;
      right = i + r[i];
    }
  }
  return r;
}
}  // namespace string_algo
// @end string_algo

// @begin graph
// @dep structure
// @exports RadixHeap dijkstra bfs bfs01 warshall_floyd topological_sort kruskal
// LCA bellman_ford scc MaxFlow EulerTour tree_diameter TwoSat MinCostFlow
/// Graph algorithms. Vertices are numbered 0, 1, ..., n - 1.
namespace graph {
/// @brief Priority queue whose keys never go below the last popped key.
///
/// Faster than `priority_queue` for Dijkstra, which always satisfies this.
/// @note Amortized O(log(max key)) per element. Keys must be non-negative.
struct RadixHeap {
  // b[i] holds the keys whose highest bit that differs from `last` is i - 1.
  vector<pair<ll, int>> b[64];
  ll last = 0;
  int size = 0;

  INLINE void push(ll key, int v) {
    b[bit_width((ull)(key ^ last))].emplace_back(key, v);
    size++;
  }

  /// @brief Removes and returns an element with the smallest key.
  pair<ll, int> pop() {
    if (b[0].empty()) {
      int i = 1;
      while (b[i].empty()) i++;
      last = ranges::min_element(b[i])->first;
      for (auto& x : b[i]) b[bit_width((ull)(x.first ^ last))].push_back(x);
      b[i].clear();
    }
    auto x = b[0].back();
    b[0].pop_back();
    size--;
    return x;
  }
};

/// @brief Shortest distances from s with non-negative edge costs.
/// @param g g[v] = {{to, cost}, ...}
/// @return dist where unreachable vertices are LINF.
/// @code
/// vector<vector<pair<int, ll>>> g(n);
/// g[u].eb(v, cost);
/// auto dist = graph::dijkstra(g, s);
/// @endcode
/// @note O((V + E) log(max distance))
vector<ll> dijkstra(const vector<vector<pair<int, ll>>>& g, int s) {
  vector<ll> dist(g.size(), LINF);
  RadixHeap que;
  dist[s] = 0;
  que.push(0, s);
  while (que.size) {
    auto [d, v] = que.pop();
    if (dist[v] < d) continue;
    for (auto& [u, cost] : g[v])
      if (chmin(dist[u], d + cost)) que.push(dist[u], u);
  }
  return dist;
}

/// @brief Shortest distances from s, counted in edges.
/// @param g g[v] = {to, ...}
/// @return dist where unreachable vertices are -1.
/// @note O(V + E)
vector<int> bfs(const vector<vector<int>>& g, int s) {
  vector<int> dist(g.size(), -1), que = {s};
  que.reserve(g.size());
  dist[s] = 0;
  for (int i = 0; i < (int)que.size(); i++) {
    int v = que[i];
    for (int u : g[v]) {
      if (dist[u] != -1) continue;
      dist[u] = dist[v] + 1;
      que.push_back(u);
    }
  }
  return dist;
}

/// @brief Shortest distances from s when every edge cost is 0 or 1.
/// @param g g[v] = {{to, cost}, ...}
/// @return dist where unreachable vertices are LINF.
/// @note O(V + E)
vector<ll> bfs01(const vector<vector<pair<int, int>>>& g, int s) {
  vector<ll> dist(g.size(), LINF);
  vector<int> cur = {s}, next;
  dist[s] = 0;
  for (ll d = 0; !cur.empty(); d++) {
    while (!cur.empty()) {
      int v = cur.back();
      cur.pop_back();
      if (dist[v] < d) continue;
      for (auto& [u, w] : g[v])
        if (chmin(dist[u], d + w)) (w ? next : cur).push_back(u);
    }
    swap(cur, next);
  }
  return dist;
}

/// @brief Shortest distances between all pairs by Warshall-Floyd.
/// @param[in,out] dist dist[i][j] is the cost of the edge i -> j, LINF when
/// there is none, and 0 when i == j. Receives the shortest distances.
/// @code
/// auto dist = vv<ll>(n, n, LINF);
/// rep(i, n) dist[i][i] = 0;
/// dist[u][v] = cost;
/// graph::warshall_floyd(dist);
/// @endcode
/// @note O(V^3). Negative costs are allowed, and dist[i][i] < 0 means that i is
/// on a negative cycle.
void warshall_floyd(vector<vector<ll>>& dist) {
  int n = dist.size();
  rep(k, n) rep(i, n) {
    ll d = dist[i][k];
    if (d == LINF) continue;
    ll *a = dist[i].data(), *b = dist[k].data();
    rep(j, n) a[j] = b[j] == LINF ? a[j] : min(a[j], d + b[j]);
  }
}

/// @brief Topological order of a directed graph by Kahn's algorithm.
/// @param g g[v] = {to, ...}
/// @return The vertices in topological order, or an empty vector when the graph
/// has a cycle.
/// @note O(V + E)
vector<int> topological_sort(const vector<vector<int>>& g) {
  int n = g.size();
  vector<int> indeg(n, 0), order;
  order.reserve(n);
  for (auto& to : g)
    for (int u : to) indeg[u]++;
  for (int i = 0; i < n; i++)
    if (indeg[i] == 0) order.push_back(i);
  for (int i = 0; i < (int)order.size(); i++)
    for (int u : g[order[i]])
      if (--indeg[u] == 0) order.push_back(u);
  if ((int)order.size() != n) return {};
  return order;
}

/// @brief Minimum spanning tree by Kruskal's algorithm.
/// @param[in,out] edges edges[i] = {cost, {u, v}}. Gets sorted by cost.
/// @return {total cost, edges of the tree}. For a disconnected graph this is
/// the minimum spanning forest, which has fewer than n - 1 edges.
/// @note O(E log E)
pair<ll, vector<pair<ll, pii>>> kruskal(int n, vector<pair<ll, pii>>& edges) {
  sort(all(edges));
  structure::UnionFind uf(n);
  ll total = 0;
  vector<pair<ll, pii>> used;
  for (auto& x : edges) {
    if ((int)used.size() == n - 1) break;
    if (uf.unite(x.second.first, x.second.second)) {
      total += x.first;
      used.push_back(x);
    }
  }
  return {total, used};
}

/// @brief Lowest common ancestor on a rooted tree.
/// @code
/// graph::LCA lca(g, root);
/// int a = lca.lca(u, v), d = lca.dist(u, v);
/// @endcode
/// @note O(n log n) to build, O(1) per query.
struct LCA {
  int n;
  vector<int> depth;  ///< distance from the root
  vector<int> in;     ///< position in the DFS preorder
  vector<int> order;  ///< vertices in the DFS preorder
  // table[0][in[v]] = in[parent of v]; table[k] is its range minimum.
  vector<vector<int>> table;

  /// @param g Adjacency list of a tree.
  LCA(const vector<vector<int>>& g, int root = 0)
      : n(g.size()), depth(n), in(n), table(1, vector<int>(n)) {
    vector<int> st = {root}, par(n, root);
    order.reserve(n);
    while (!st.empty()) {
      int v = st.back();
      st.pop_back();
      in[v] = order.size();
      table[0][in[v]] = in[par[v]];
      order.push_back(v);
      for (int u : g[v]) {
        if (u == par[v]) continue;
        par[u] = v;
        depth[u] = depth[v] + 1;
        st.push_back(u);
      }
    }
    for (int k = 1; 2 * k <= n; k *= 2) {
      auto& t = table.back();
      vector<int> s(t.size() - k);
      for (int i = 0; i < (int)s.size(); i++) s[i] = min(t[i], t[i + k]);
      table.push_back(move(s));
    }
  }

  /// @brief Returns the lowest common ancestor of u and v.
  int lca(int u, int v) const {
    if (u == v) return u;
    int l = in[u], r = in[v];
    if (l > r) swap(l, r);
    int k = __lg(r - l);
    return order[min(table[k][l + 1], table[k][r + 1 - (1 << k)])];
  }

  /// @brief Returns the number of edges on the path between u and v.
  int dist(int u, int v) const {
    return depth[u] + depth[v] - 2 * depth[lca(u, v)];
  }
};

/// @brief Shortest distances from s, negative edge costs allowed.
/// @param edges edges[i] = {from, to, cost}
/// @return dist where unreachable vertices are LINF, and vertices reachable
/// through a negative cycle are -LINF.
/// @note O(VE). Stops as soon as a round changes nothing.
vector<ll> bellman_ford(int n, const vector<tuple<int, int, ll>>& edges,
                        int s) {
  vector<ll> dist(n, LINF);
  dist[s] = 0;
  bool changed = true;
  for (int i = 0; i < n - 1 && changed; i++) {
    changed = false;
    for (auto& [u, v, w] : edges) {
      if (dist[u] != LINF && dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        changed = true;
      }
    }
  }
  // Only a negative cycle can still improve a distance. Spread -LINF from it.
  changed = true;
  for (int i = 0; i < n - 1 && changed; i++) {
    changed = false;
    for (auto& [u, v, w] : edges) {
      if (dist[u] != LINF && dist[v] != -LINF && dist[u] + w < dist[v]) {
        dist[v] = -LINF;
        changed = true;
      }
    }
  }
  return dist;
}

/// @brief Strongly connected components by Tarjan's algorithm.
/// @param g g[v] = {to, ...}
/// @return comp where comp[v] is the component of v. Components are numbered in
/// topological order: an edge v -> u means comp[v] <= comp[u].
/// @note O(V + E), without recursion.
vector<int> scc(const vector<vector<int>>& g) {
  int n = g.size(), now = 0, cnt = 0;
  vector<int> ord(n, -1), low(n), par(n, -1), it(n), comp(n), st;
  auto visit = [&](int v) {
    ord[v] = low[v] = now++;
    st.push_back(v);
  };
  for (int root = 0; root < n; root++) {
    if (ord[root] >= 0) continue;
    visit(root);
    for (int v = root; v >= 0;) {
      if (it[v] < (int)g[v].size()) {
        int u = g[v][it[v]++];
        if (ord[u] < 0) {
          par[u] = v;
          visit(u);
          v = u;
        } else
          chmin(low[v], ord[u]);
        continue;
      }
      if (low[v] == ord[v]) {
        for (int u = -1; u != v;) {
          u = st.back();
          st.pop_back();
          ord[u] = n;
          comp[u] = cnt;
        }
        cnt++;
      }
      if (par[v] >= 0) chmin(low[par[v]], low[v]);
      v = par[v];
    }
  }
  for (int& c : comp) c = cnt - 1 - c;
  return comp;
}

/// @brief Maximum flow by Dinic's algorithm.
/// @code
/// graph::MaxFlow mf(n);
/// mf.add_edge(u, v, cap);
/// ll flow = mf.max_flow(s, t);
/// // mf.level[v] >= 0 now tells that v is on the s side of a minimum cut.
/// @endcode
/// @note O(V^2 E), and O(E sqrt(V)) for bipartite matching.
struct MaxFlow {
  struct Edge {
    int to, rev;
    ll cap;  ///< remaining capacity
  };

  int n;
  vector<vector<Edge>> graph;
  vector<int> level, iter;

  MaxFlow(int n_) : n(n_), graph(n_), level(n_), iter(n_) {}

  /// @brief Adds a directed edge.
  void add_edge(int from, int to, ll cap) {
    int i = graph[from].size(), j = graph[to].size() + (from == to);
    graph[from].push_back({to, j, cap});
    graph[to].push_back({from, i, 0});
  }

  /// @brief Returns how much of `up` can be sent from s to v.
  ll dfs(int v, int s, ll up) {
    if (v == s) return up;
    ll res = 0;
    for (int& i = iter[v]; i < (int)graph[v].size(); i++) {
      Edge& e = graph[v][i];
      if (level[v] <= level[e.to]) continue;
      Edge& r = graph[e.to][e.rev];
      if (r.cap == 0) continue;
      ll d = dfs(e.to, s, min(up - res, r.cap));
      e.cap += d;
      r.cap -= d;
      res += d;
      if (res == up) return res;
    }
    level[v] = n;
    return res;
  }

  /// @brief Returns the maximum flow from s to t (s != t).
  ll max_flow(int s, int t) {
    ll flow = 0;
    vector<int> que(n);
    while (true) {
      fill(all(level), -1);
      level[s] = 0;
      que[0] = s;
      for (int i = 0, k = 1; i < k && level[t] < 0; i++) {
        for (auto& e : graph[que[i]]) {
          if (e.cap == 0 || level[e.to] >= 0) continue;
          level[e.to] = level[que[i]] + 1;
          que[k++] = e.to;
        }
      }
      if (level[t] < 0) return flow;
      fill(all(iter), 0);
      flow += dfs(t, s, LLONG_MAX);
    }
  }
};

/// @brief Euler tour that turns subtree queries into range queries.
///
/// The subtree of v is the range [in[v], out[v]) of the DFS preorder.
/// @code
/// graph::EulerTour et(g, root);
/// bit.add(et.in[v], x);
/// ll s = bit.sum(et.in[v], et.out[v]);  // sum over the subtree of v
/// @endcode
/// @note O(n)
struct EulerTour {
  vector<int> in, out;
  int timer;

  /// @param g Adjacency list of a tree.
  EulerTour(const vector<vector<int>>& g, int root = 0)
      : in(g.size()), out(g.size()), timer(0) {
    int n = (int)g.size();
    vector<int> it(n, 0), par(n, -1);
    vector<int> st;
    st.push_back(root);
    in[root] = timer++;
    while (!st.empty()) {
      int v = st.back();
      if (it[v] < (int)g[v].size()) {
        int u = g[v][it[v]++];
        if (u == par[v]) continue;
        par[u] = v;
        in[u] = timer++;
        st.push_back(u);
      } else {
        out[v] = timer;
        st.pop_back();
      }
    }
  }

  /// @brief Returns whether u is an ancestor of v or v itself.
  bool is_ancestor(int u, int v) const {
    return in[u] <= in[v] && out[v] <= out[u];
  }
};

/// @brief Diameter of a tree.
/// @return {number of edges, {u, v}} where u and v are its two ends.
/// @code
/// auto [diam, uv] = graph::tree_diameter(g);
/// @endcode
/// @note O(n)
pair<int, pii> tree_diameter(const vector<vector<int>>& g) {
  auto farthest = [&](int s) {
    auto d = bfs(g, s);
    int u = max_element(all(d)) - d.begin();
    return pii(u, d[u]);
  };
  int u = farthest(0).first;
  auto [v, diam] = farthest(u);
  return {diam, {u, v}};
}

/// @brief 2-SAT solver for n boolean variables.
/// @code
/// graph::TwoSat ts(n);
/// ts.add_clause(i, true, j, false);  // x_i or not x_j
/// if (ts.satisfiable()) { bool xi = ts.ans[i]; }
/// @endcode
/// @note O(number of variables + number of clauses)
struct TwoSat {
  int n;
  vector<vector<int>> g;
  vector<bool> ans;  ///< a satisfying assignment, valid after `satisfiable`
  TwoSat(int n_ = 0) : n(n_), g(2 * n_), ans(n_) {}

  /// @brief Adds the clause (x_i == f) or (x_j == gj).
  void add_clause(int i, bool f, int j, bool gj) {
    g[2 * i + !f].push_back(2 * j + gj);
    g[2 * j + !gj].push_back(2 * i + f);
  }

  /// @brief Returns whether all clauses can hold at once, and fills `ans`.
  bool satisfiable() {
    auto id = scc(g);
    for (int i = 0; i < n; i++) {
      if (id[2 * i] == id[2 * i + 1]) return false;
      ans[i] = id[2 * i] < id[2 * i + 1];
    }
    return true;
  }
};

/// @brief Minimum cost flow by successive shortest paths.
/// @code
/// graph::MinCostFlow mcf(n);
/// mcf.add_edge(u, v, cap, cost);
/// auto [flow, cost] = mcf.min_cost_flow(s, t, maxf);
/// @endcode
/// @note One Dijkstra per augmentation. Costs must be non-negative.
struct MinCostFlow {
  struct Edge {
    int to, rev;
    ll cap, cost;  ///< remaining capacity and cost per unit
  };
  int n;
  vector<vector<Edge>> g;
  MinCostFlow(int n_) : n(n_), g(n_) {}

  /// @brief Adds a directed edge with cost >= 0.
  void add_edge(int from, int to, ll cap, ll cost) {
    int i = g[from].size(), j = g[to].size() + (from == to);
    g[from].push_back({to, j, cap, cost});
    g[to].push_back({from, i, 0, -cost});
  }

  /// @brief Sends up to maxf units from s to t as cheaply as possible.
  /// @return {flow, cost}. flow < maxf when the graph cannot carry maxf.
  pair<ll, ll> min_cost_flow(int s, int t, ll maxf) {
    ll flow = 0, cost = 0;
    vector<ll> h(n, 0), dist(n);
    vector<Edge*> from(n);  // edge to the previous vertex of the path
    while (flow < maxf) {
      fill(all(dist), LINF);
      dist[s] = 0;
      RadixHeap que;
      que.push(0, s);
      while (que.size) {
        auto [d, v] = que.pop();
        if (v == t) break;
        if (dist[v] < d) continue;
        for (auto& e : g[v]) {
          if (e.cap > 0 && chmin(dist[e.to], d + e.cost + h[v] - h[e.to])) {
            from[e.to] = &g[e.to][e.rev];
            que.push(dist[e.to], e.to);
          }
        }
      }
      if (dist[t] == LINF) break;
      for (int v = 0; v < n; v++) h[v] += min(dist[v], dist[t]);
      ll d = maxf - flow;
      auto forward = [&](Edge* e) -> Edge& { return g[e->to][e->rev]; };
      for (int v = t; v != s; v = from[v]->to) chmin(d, forward(from[v]).cap);
      for (int v = t; v != s; v = from[v]->to) {
        from[v]->cap += d;
        forward(from[v]).cap -= d;
      }
      flow += d;
      cost += d * h[t];
    }
    return {flow, cost};
  }
};
}  // namespace graph
// @end graph

// @begin util
// @exports argsort rle rotate90
/// @brief Returns the indices that sort v in ascending order. Ties keep the
/// original order.
/// @code
/// for (int i : argsort(a)) {}  // from the smallest a[i]
/// @endcode
/// @note O(n log n)
template <typename T>
vector<int> argsort(const vector<T>& v) {
  vector<int> idx(sz(v));
  if constexpr (is_arithmetic_v<T>) {
    vector<pair<T, int>> w(sz(v));
    rep(i, sz(v)) w[i] = {v[i], i};
    sort(all(w));
    rep(i, sz(v)) idx[i] = w[i].second;
  } else {
    iota(all(idx), 0);
    sort(all(idx),
         [&](int i, int j) { return v[i] < v[j] || (v[i] == v[j] && i < j); });
  }
  return idx;
}

/// @brief Run-length encoding: {{value, length}, ...}.
/// @code
/// for (auto [c, len] : rle(s)) {}  // "aabccc" gives (a, 2), (b, 1), (c, 3)
/// @endcode
/// @note O(n)
template <typename T>
vector<pair<T, int>> rle(const vector<T>& v) {
  vector<pair<T, int>> res;
  for (const auto& x : v) {
    if (res.empty() || res.back().first != x)
      res.emplace_back(x, 1);
    else
      res.back().second++;
  }
  return res;
}

/// @brief Run-length encoding of a string.
inline vector<pair<char, int>> rle(const string& s) {
  vector<pair<char, int>> res;
  for (char c : s) {
    if (res.empty() || res.back().first != c)
      res.emplace_back(c, 1);
    else
      res.back().second++;
  }
  return res;
}

/// @brief Rotates a non-empty grid by 90 degrees clockwise.
/// @note O(hw)
template <typename T>
vector<vector<T>> rotate90(const vector<vector<T>>& a) {
  int h = sz(a), w = sz(a[0]);
  vector<vector<T>> b(w, vector<T>(h));
  rep(i, h) rep(j, w) b[j][h - 1 - i] = a[i][j];
  return b;
}
// @end util

#ifndef TESTING
int main() {
  fastio();

  return 0;
}
#endif
