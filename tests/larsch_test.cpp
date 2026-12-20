#include "../LARSCH.hpp"
#include <algorithm>
#include <iostream>
#include <random>

using namespace std;
using ll = long long;

// cost(i,j) は将来の行を読んでもよいが、列 j は確定済みでなければならない。
template<class F, class Compare>
void check(int n, F value, Compare comp) {
    int now = 0;
    auto cost = [&](int i, int j) {
        assert(0 <= j && j <= now && now <= i && i < n);
        return value(i, j);
    };
    LARSCH solver(n, cost, comp);
    for (; now < n; ++now) {
        int best = 0;
        for (int j = 1; j <= now; ++j) {
            if (comp(value(now, j), value(now, best))) best = j;
        }
        assert(solver.get_argmin() == best);
    }
}

// 値そのものの Monge 性を仮定せず、右列が優れるようになった後の逆転だけを検査。
template<class Compare>
void exhaustive(int n, int base, Compare comp) {
    vector<vector<int>> a(n, vector<int>(n));
    int count = 1;
    for (int i = 0; i < n * (n + 1) / 2; ++i) count *= base;
    for (int mask = 0; mask < count; ++mask) {
        int x = mask;
        for (int i = 0; i < n; ++i) for (int j = 0; j <= i; ++j) {
            a[i][j] = x % base;
            x /= base;
        }
        bool ok = true;
        for (int l = 0; l < n; ++l) for (int r = l + 1; r < n; ++r) {
            for (int i = r + 1; i < n; ++i) {
                if (comp(a[i - 1][r], a[i - 1][l]) && !comp(a[i][r], a[i][l])) ok = false;
            }
        }
        if (ok) check(n, [&](int i, int j) { return a[i][j]; }, comp);
    }
}

int main() {
    exhaustive(4, 3, less<>{});
    exhaustive(5, 2, less<>{});
    exhaustive(4, 3, greater<>{});
    exhaustive(5, 2, greater<>{});

    mt19937 rng(3896);
    for (int it = 0; it < 2000; ++it) {
        int n = int(rng() % 130);
        vector<ll> x(n + 1), y(n + 1), a(n + 1), b(n + 1);
        for (int i = 1; i <= n; ++i) {
            x[i] = x[i - 1] + rng() % 4;
            y[i] = y[i - 1] + rng() % 4;
            a[i] = int(rng() % 1000) - 500;
            b[i] = int(rng() % 1000) - 500;
        }
        auto w = [&](int l, int r) {
            assert(0 <= l && l < r && r <= n);
            return a[l] + b[r] - x[l] * y[r];
        };
        auto [dp, pre] = monge_shortest_path(n, w);
        vector<ll> want(n + 1);
        vector<int> parent(n + 1, -1);
        for (int r = 1; r <= n; ++r) {
            for (int l = 0; l < r; ++l) {
                ll t = want[l] + w(l, r);
                if (l == 0 || t < want[r]) want[r] = t, parent[r] = l;
            }
        }
        assert(dp == want && pre == parent);
        check(n, [&](int i, int j) { return want[j] + w(j, i + 1); }, less<>{});
    }

    for (int n : {0, 1, 2, 3, 7, 8, 9, 31, 32, 33, 200000}) {
        for (int mode = 0; mode < 3; ++mode) {
            int now = 0;
            ll calls = 0;
            auto cost = [&](int i, int j) {
                assert(0 <= j && j <= now && now <= i && i < n);
                ++calls;
                ll d = j - (mode == 1 ? i : i / 3);
                return mode == 0 ? 0LL : d * d;
            };
            LARSCH solver(n, cost);
            for (; now < n; ++now) {
                int j = solver.get_argmin();
                assert(j == (mode == 0 ? 0 : mode == 1 ? now : now / 3));
            }
            assert(calls <= 20LL * n);
        }
    }
    auto [d, p] = monge_shortest_path<__int128_t>(10, [](int, int) { return -(1LL << 60); });
    assert(d[10] == -__int128_t(10) * (1LL << 60) && p[10] == 9);
    cout << "LARSCH and monge_shortest_path PASS\n";
}
