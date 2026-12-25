// g++ -std=c++17 -O2 -DNDEBUG tests/dynamic_segtree_bench.cpp -o bench
// Optional: -DDYNAMIC_SEGTREE_HEADER='"/absolute/path/to/other.hpp"'
// Each line reports workload, CPU milliseconds, and a result checksum.
#include <bits/stdc++.h>
#ifndef DYNAMIC_SEGTREE_HEADER
#define DYNAMIC_SEGTREE_HEADER "../dynamic_segtree.hpp"
#endif
#include DYNAMIC_SEGTREE_HEADER

using namespace std;
using ll = long long;
ll sum(ll x, ll y) { return x + y; }
ll e() { return 0; }
ll maximum(ll x, ll y) { return max(x, y); }
ll combine_bits(ll x, ll y) { return x | y; }
struct Affine { unsigned a, b; };
Affine compose(Affine x, Affine y) {
    return {y.a * x.a, y.a * x.b + y.b};
}
Affine identity() { return {1, 0}; }
ll one(ll l, ll r) { return r - l; }
using Seg = dynamic_segtree<ll, sum, e>;
using Custom = dynamic_segtree<ll, sum, e, one>;
unsigned long long check = 0;

template<class F> void run(string name, F f) {
    auto t = clock();
    unsigned long long x = f();
    double ms = 1000.0 * (clock() - t) / CLOCKS_PER_SEC;
    check = check * 317 + x;
    cout << name << " " << ms << " " << x << endl;
}

int main(int argc, char** argv) {
    int n = argc > 1 ? atoi(argv[1]) : 200000;
    if (n <= 0 || n > 10000000) return 1;
    mt19937_64 g(8618);
    const ll N = 1LL << 60;
    vector<ll> a(n), b(n), l(n), r(n), v(n), w(n);
    for (int i = 0; i < n; ++i) {
        a[i] = ll(g() % N) - N / 2;
        w[i] = ll(g() % N) - N / 2;
        l[i] = min(a[i], w[i]);
        r[i] = max(a[i], w[i]) + 1;
        v[i] = g() % 31 + 1;
    }
    b = a;
    shuffle(b.begin(), b.end(), g);
    Seg t(-N / 2, N / 2);
    t.reserve(n);
    run("insert", [&] {
        for (int i = 0; i < n; i++) t.set(a[i], v[i]);
        return t.all_prod();
    });
    run("overwrite", [&] {
        for (int i = 0; i < n; i++) t.multiply(b[i], 3);
        return t.all_prod();
    });
    run("get", [&] {
        ll x = 0;
        for (int i = 0; i < n; i++) x += t.get(b[i]);
        return x;
    });
    run("miss", [&] {
        ll x = 0;
        for (int i = 0; i < n; i++) x += t.get(w[i]);
        return x;
    });
    run("prod", [&] {
        ll x = 0;
        for (int i = 0; i < n; i++) x += t.prod(l[i], r[i]);
        return x;
    });
    run("prefix", [&] {
        ll x = 0;
        for (int i = 0; i < n; i++) x += t.prod(-N / 2, w[i]);
        return x;
    });
    run("kth", [&] {
        ll x = 0;
        for (int i = 0; i < n; i++)
            x ^= t.max_right(-N / 2, [&](ll s) { return s <= ((i * 1000003LL) % (19 * n)); });
        return x;
    });
    run("search", [&] {
        ll x = 0;
        for (int i = 0; i < n; i++) {
            auto ok = [&](ll s) { return s <= v[i] * n / 3; };
            x ^= i % 2 ? t.max_right(w[i], ok) : t.min_left(w[i], ok);
        }
        return x;
    });
    run("erase", [&] {
        for (int i = 0; i < n; i++) t.reset(b[i], b[i] + 1);
        return t.all_prod();
    });
    run("reuse", [&] {
        for (int i = 0; i < n; i++) t.set(a[i], v[i]);
        return t.all_prod();
    });
    run("resetmix", [&] {
        ll x = 0;
        for (int i = 0; i < n; i++) {
            t.reset(w[i], min(N / 2, w[i] + (N / n) * 3));
            t.set(a[i], 1);
            x += t.all_prod();
        }
        return x;
    });
    {
        Seg d(n);
        run("sorted", [&] {
            for (int i = 0; i < n; i++) d.set(i, v[i]);
            return d.all_prod();
        });
    }
    {
        Seg d;
        run("build", [&] { d = Seg(v); return d.all_prod(); });
        run("dense", [&] {
            ll x = 0;
            for (int i = 0; i < n; i++) {
                int p = (a[i] + N / 2) % n, q = (w[i] + N / 2) % n;
                if (i % 2) d.set(p, q);
                else x += d.prod(min(p, q), max(p, q));
            }
            return x;
        });
    }
    {
        Seg d(-N / 2, N / 2);
        run("mixed", [&] {
            ll x = 0;
            for (int i = 0; i < n; i++) {
                if (i % 2) d.set(a[i], v[i]);
                else x += d.prod(l[i], r[i]);
            }
            return x;
        });
    }
    {
        Custom d(-N / 2, N / 2);
        d.reserve(n);
        run("custom_set", [&] {
            for (int i = 0; i < n; i++) d.set(a[i], v[i]);
            return d.all_prod();
        });
        run("custom_prod", [&] {
            ll x = 0;
            for (int i = 0; i < n; i++) x ^= d.prod(l[i], r[i]);
            return x;
        });
        run("custom_search", [&] {
            ll x = 0;
            for (int i = 0; i < n; i++) {
                auto ok = [&](ll s) { return s <= N / 6; };
                x ^= i % 2 ? d.max_right(w[i], ok) : d.min_left(w[i], ok);
            }
            return x;
        });
    }
    // Interleaved queries and writes without preallocation, on independent
    // coordinates. Keep both directions and several different monoids.
    auto online = [&](auto tree, const string& name) {
        run(name, [&] {
            unsigned long long x = 0;
            for (int i = 0; i < n; ++i) {
                x += tree.prod(-N, w[i] + 1);
                tree.multiply(a[i], v[i]);
            }
            return x + tree.all_prod();
        });
        run(name + "_suffix", [&] {
            unsigned long long x = 0;
            for (int i = 0; i < n; ++i) {
                x += tree.prod(a[i], N);
                tree.multiply(w[i], v[i]);
            }
            return x + tree.all_prod();
        });
    };
    using MaxTree = dynamic_segtree<ll, maximum, e>;
    online(Seg(-N, N), "online_sum");
    online(MaxTree(-N, N), "online_max");
    online(dynamic_segtree<ll, combine_bits, e>(-N, N), "online_or");
    run("online_affine", [&] {
        dynamic_segtree<Affine, compose, identity> d(-N, N);
        unsigned long long x = 0;
        for (int i = 0; i < n; ++i) {
            x += d.prod(w[i], N).b;
            d.multiply(a[i], {unsigned(v[i]) | 1U, unsigned(w[i])});
        }
        return x + d.all_prod().b;
    });
    run("two_trees", [&] {
        MaxTree x(-N, N), y(-N, N);
        unsigned long long total = 0;
        for (int i = 0; i < n; ++i) {
            ll p = x.prod(a[i], N);
            y.multiply(a[i] + v[i], p + 1);
            ll q = y.prod(-N, a[i] + 1);
            x.multiply(a[i] - v[i], q + 1);
            total += p + q;
        }
        return total;
    });
    cerr << "checksum " << check << "\n";
}
