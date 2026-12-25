#include "../dynamic_segtree.hpp"
#include <algorithm>
#include <climits>
#include <iostream>
#include <random>
#include <string>
#ifdef CHECK_ACL
#include <atcoder/segtree.hpp>
#endif

using ll = long long;
using U = unsigned long long;
using std::string;
using std::vector;

ll add(ll x, ll y) { return x + y; }
ll zero() { return 0; }
bool small(ll x) { return x <= 7; }
using Tree = dynamic_segtree<ll, add, zero>;

void sums(std::mt19937& rng) {
    Tree empty;
    assert(empty.all_prod() == 0 && empty.max_right<small>(0) == 0);
    assert(empty.min_left<small>(0) == 0);
    for (int n = 0; n <= 96; ++n) {
        vector<ll> a(n);
        if (n % 2) for (ll& x : a) x = rng() % 9;
        Tree t = n % 2 ? Tree(a) : Tree(n);
#ifdef CHECK_ACL
        atcoder::segtree<ll, add, zero> acl(a);
#endif
        for (int it = 0; it < 1200; ++it) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            if (it % 7 == 0) {
                t.reset(l, r);
                std::fill(a.begin() + l, a.begin() + r, 0);
#ifdef CHECK_ACL
                for (int j = l; j < r; ++j) acl.set(j, 0);
#endif
            } else if (n) {
                int p = rng() % n;
                ll x = rng() % 12;
                if (it & 1) { t.set(p, x); a[p] = x; }
                else { t.multiply(p, x); a[p] += x; }
#ifdef CHECK_ACL
                acl.set(p, a[p]);
#endif
            }
            const Tree& s = t;
            ll total = 0, sub = 0;
            for (int p = 0; p < n; ++p) {
                total += a[p];
                if (l <= p && p < r) sub += a[p];
            }
            assert(s.all_prod() == total && s.prod(l, r) == sub);
            if (l < n) assert(s.get(l) == a[l]);
            ll k = rng() % 77;
            auto ok = [k](ll x) { return x <= k; };
            int x = l, y = r;
            ll sum = 0;
            while (x < n && ok(sum + a[x])) sum += a[x++];
            sum = 0;
            while (y && ok(a[y - 1] + sum)) sum += a[--y];
            assert(s.max_right(l, ok) == x && s.min_left(r, ok) == y);
#ifdef CHECK_ACL
            assert(s.prod(l, r) == acl.prod(l, r) && s.all_prod() == acl.all_prod());
            assert(s.max_right(l, ok) == acl.max_right(l, ok));
            assert(s.min_left(r, ok) == acl.min_left(r, ok));
            assert(s.max_right<small>(l) == acl.max_right<small>(l));
            assert(s.min_left<small>(r) == acl.min_left<small>(r));
#endif
        }
    }
}

string cat(const string& a, const string& b) { return a + b; }
string blank() { return ""; }
string letters(ll l, ll r) {
    string s;
    while (l < r) { s += char('a' + (l + 120) % 5); ++l; }
    return s;
}
using Text = dynamic_segtree<string, cat, blank, letters>;

void noncommutative(std::mt19937& rng) {
    for (int n = 0; n <= 48; ++n) {
        int base = n % 2 ? -n / 2 : 0;
        vector<string> v(n, "X");
        Text t = n % 2 ? Text(base, base + n) : Text(v);
        if (n % 2) for (int i = 0; i < n; ++i) v[i] = letters(base+i, base+i+1);
        for (int it = 0; it < 450; ++it) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            if (it % 4 == 0) {
                t.reset(base+l, base+r);
                for (int i = l; i < r; ++i) v[i] = letters(base+i, base+i+1);
            } else if (n) {
                int p = rng() % n;
                if (it % 4 == 1) { t.set(base+p, ""); v[p] = ""; }
                else { t.multiply(base+p, "Y"); v[p] += "Y"; }
            }
            string all, sub;
            for (int j = 0; j < n; ++j) {
                all += v[j];
                if (l <= j && j < r) sub += v[j];
                assert(t.get(base+j) == v[j]);
            }
            assert(t.prod(base+l, base+r) == sub && t.all_prod() == all);
            auto prefix = [&](const string& x) { return sub.compare(0, x.size(), x) == 0; };
            auto suffix = [&](const string& x) {
                return x.size() <= sub.size() && sub.compare(sub.size()-x.size(), x.size(), x) == 0;
            };
            int x = r, y = l;
            while (x < n && v[x].empty()) ++x;
            while (y && v[y-1].empty()) --y;
            assert(t.max_right(base+l, prefix) == base+x);
            assert(t.min_left(base+r, suffix) == base+y);
        }
    }
}

U plus_u(U a, U b) { return a + b; }
U nil() { return 0; }
U ones(ll l, ll r) { return U(r) - U(l); }

void extremes() {
    using T = dynamic_segtree<U, plus_u, nil, ones>;
    T t(LLONG_MIN, LLONG_MAX);
    auto ok = [](U x) { return x <= (1ULL << 63); };
    assert(t.all_prod() == ULLONG_MAX);
    std::mt19937_64 rng(8618);
    for (int i = 0; i < 5000; ++i) {
        ll p = ll(rng());
        U cap = rng();
        auto fits = [cap](U len) { return len <= cap; };
        ll l = t.min_left(p, fits), r = t.max_right(p, fits);
        assert(U(p) - U(l) == std::min(cap, U(p) - U(LLONG_MIN)));
        assert(U(r) - U(p) == std::min(cap, U(LLONG_MAX) - U(p)));
    }
    assert(t.max_right(LLONG_MIN, ok) == 0 && t.min_left(LLONG_MAX, ok) == -1);
    t.reserve(4);
    for (ll p : {LLONG_MIN, -1LL, 0LL, LLONG_MAX-1}) t.set(p, 0);
    assert(t.prod(LLONG_MIN, LLONG_MAX) == ULLONG_MAX - 4);
    assert(t.max_right(LLONG_MIN, ok) == 3 && t.min_left(LLONG_MAX, ok) == -4);
    t.reset(-1, 1);
    T copy = t;
    t.reset(LLONG_MIN, LLONG_MAX);
    assert(t.all_prod() == ULLONG_MAX);
    auto moved = std::move(copy);
    moved.multiply(1, 1);
    assert(moved.get(1) == 2 && moved.all_prod() == ULLONG_MAX - 1);
    assert(t.get(1) == 1);
    Tree repeated(-1000, 1000);
    repeated.reserve(1000);
    for (int b = 0; b < 80; ++b) {
        for (int i = -1000; i < 1000; i += 2) repeated.set(i, i + 1001);
        assert(repeated.all_prod() == 1000000);
        repeated.reset(-1000, 1000);
        assert(repeated.all_prod() == 0);
    }
}

// Force every branch bit, including the sign bit, on a single descent.
void deep_paths() {
    Tree t(LLONG_MIN, LLONG_MAX);
    vector<ll> keys{LLONG_MIN, 0};
    for (int i = 0; i < 63; ++i) keys.push_back(1LL << i);
    for (int round = 0; round < 4; ++round) {
        for (ll p : keys) t.set(p, 1);
        t.multiply(0, 2);
        assert(t.get(0) == 3 && t.all_prod() == 67);
        for (int i = 0; i < int(keys.size()); ++i) {
            ll p = keys[i];
            ll before = i + (i >= 2 ? 2 : 0);
            ll after = 67 - before - (p == 0 ? 3 : 1);
            assert(t.prod(LLONG_MIN, p) == before);
            assert(t.max_right(LLONG_MIN, [=](ll x) { return x <= before; }) == p);
            assert(t.min_left(LLONG_MAX, [=](ll x) { return x <= after; }) == p+1);
        }
        t.reset(0, 1);
        assert(t.all_prod() == 64 && t.get(0) == 0);
        t.reset(LLONG_MIN, LLONG_MAX);
        std::reverse(keys.begin(), keys.end());
        for (ll p : keys) t.set(p, 1);
        std::reverse(keys.begin(), keys.end());
        t.reset(-1, 1LL << 61);
        assert(t.all_prod() == 3);
        t.reset(LLONG_MIN, LLONG_MAX);
    }
}

// Gaps on both sides of a branch must be folded in coordinate order.
void sparse_text() {
    Text t(-100, 101);
    vector<string> a(201);
    for (int i = -100; i <= 100; ++i) a[i+100] = letters(i,i+1);
    for (int i : {-97, -47, -46, -3, 0, 9, 21, 22, 76, 97}) {
        a[i+100] = i % 2 ? "ST" : "";
        t.set(i, a[i+100]);
    }
    t.reset(-45, 9);
    for (int i = -45; i < 9; ++i) a[i+100] = letters(i,i+1);
    for (int l = -100; l <= 101; ++l) {
        string want;
        for (int r = l; r <= 101; ++r) {
            assert(t.prod(l,r) == want);
            if (r < 101) want += a[r+100];
        }
    }
}

// Every combination of trailing blocks appears at some non-power-of-two size.
void dense_build() {
    for (int n = 0; n <= 1025; ++n) {
        vector<ll> a(n);
        for (int i = 0; i < n; ++i) a[i] = i + 1;
        Tree t(a);
        auto sum = [](ll r) { return r * (r + 1) / 2; };
        assert(t.all_prod() == sum(n));
        for (int i = 0; i < n; ++i) {
            assert(t.get(i) == i + 1);
            assert(t.prod(i, n) == sum(n) - sum(i));
        }
        t.reset(n/4, n);
        assert(t.all_prod() == sum(n/4));
        for (int i = n - 1; i >= n/4; --i) t.set(i, i + 1);
        assert(t.all_prod() == sum(n));
    }
}

int main() {
    std::mt19937 rng(8618);
    sums(rng);
    noncommutative(rng);
    extremes();
    dense_build();
    deep_paths();
    sparse_text();
    std::cout << "OK\n";
}
