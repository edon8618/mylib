#include "../LARSCH.hpp"
#include <algorithm>
#include <iostream>
#include <random>

using namespace std;
using ll = long long;

// 遷移先は先読みできるが、遷移元は確定済みの頂点に限る。
template<class F, class Compare>
void check(int n, F value, Compare comp) {
    int now = 1;
    auto cost = [&](int from, int to) {
        assert(0 <= from && from < now && now <= to && to <= n);
        return value(from, to);
    };
    LARSCH solver(n + 1, cost, comp);
    for (; now <= n; ++now) {
        int best = 0;
        for (int j = 1; j < now; ++j) {
            if (comp(value(j, now), value(best, now))) best = j;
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
        if (ok) check(n, [&](int from, int to) { return a[to - 1][from]; }, comp);
    }
}

// 両 API が同じ頂点番号で同じ距離・遷移元を返すことを確認する。
void check_frog(const vector<ll>& x, ll c, const vector<ll>& want, const vector<int>& parent) {
    int n = int(x.size());
    auto w = [&](ll from, ll to) {
        ll d = x[to] - x[from];
        return d * d + c;
    };
    auto [dist, pre] = monge_shortest_path(n, w);
    assert(dist == want && pre == parent);
    vector<ll> dp(n);
    auto cost = [&](ll from, ll to) {
        return dp[from] + c + (x[to] - x[from]) * (x[to] - x[from]);
    };
    LARSCH solver(n, cost);
    for (ll to = 1; to < n; ++to) {
        ll from = solver.get_argmin();
        dp[to] = cost(from, to);
        assert(from == pre[to] && dp[to] == dist[to]);
    }
}

int main() {
    check_frog({}, 5, {}, {});
    check_frog({0}, 5, {0}, {-1});
    check_frog({0, 1, 2, 3, 4, 5}, 5, {0, 6, 9, 14, 18, 23}, {-1, 0, 0, 0, 2, 2});
    check_frog({0, 2, 5, 6, 10}, 4, {0, 8, 21, 26, 46}, {-1, 0, 1, 2, 3});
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
        auto [dp, pre] = monge_shortest_path(n + 1, w);
        vector<ll> want(n + 1);
        vector<int> parent(n + 1, -1);
        for (int r = 1; r <= n; ++r) {
            for (int l = 0; l < r; ++l) {
                ll t = want[l] + w(l, r);
                if (l == 0 || t < want[r]) want[r] = t, parent[r] = l;
            }
        }
        assert(dp == want && pre == parent);
        check(n, [&](int from, int to) { return want[from] + w(from, to); }, less<>{});
    }

    for (int n : {0, 1, 2, 3, 7, 8, 9, 31, 32, 33, 200000}) {
        for (int mode = 0; mode < 3; ++mode) {
            int now = 1;
            ll calls = 0;
            auto cost = [&](int from, int to) {
                assert(0 <= from && from < now && now <= to && to <= n);
                ++calls;
                ll d = from - (mode == 1 ? to - 1 : (to - 1) / 3);
                return mode == 0 ? 0LL : d * d;
            };
            LARSCH solver(n + 1, cost);
            for (; now <= n; ++now) {
                int from = solver.get_argmin();
                assert(from == (mode == 0 ? 0 : mode == 1 ? now - 1 : (now - 1) / 3));
            }
            assert(calls <= 20LL * n);
        }
    }
    auto [d, p] = monge_shortest_path<__int128_t>(11, [](int, int) { return -(1LL << 60); });
    assert(d[10] == -__int128_t(10) * (1LL << 60) && p[10] == 9);
    cout << "LARSCH and monge_shortest_path PASS\n";
}
