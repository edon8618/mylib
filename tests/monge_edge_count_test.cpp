#include "../MongeShortestPath.hpp"
#include <iostream>
#include <random>

using namespace std;
using ll = long long;

// 全ての中継点集合を列挙し、コストだけでなく復元された頂点列も検査する。
template<class W>
void check(int n, W w) {
    constexpr ll inf = numeric_limits<ll>::max();
    vector<ll> best(n + 1, inf);
    if (!n) best[0] = 0;
    else for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        int last = 0, edges = 0;
        ll cost = 0;
        for (int i = 1; i <= n; ++i) {
            if (i != n && !(mask >> (i - 1) & 1)) continue;
            cost += w(last, i);
            last = i;
            ++edges;
        }
        best[edges] = min(best[edges], cost);
    }
    ll prefix = inf;
    for (int k = -1; k <= n + 2; ++k) {
        ll exact = 0 <= k && k <= n ? best[k] : inf;
        prefix = min(prefix, exact);
        for (bool limited : {false, true}) {
            auto result = limited ? monge_shortest_path_at_most(n + 1, k, w)
                                  : monge_shortest_path_exact(n + 1, k, w);
            const auto& path = result.second;
            ll want = limited ? prefix : exact;
            assert(result.first == want);
            assert(path.empty() == (want == inf));
            if (path.empty()) continue;
            assert(path.front() == 0 && path.back() == n);
            assert(limited ? int(path.size()) - 1 <= k : int(path.size()) - 1 == k);
            ll sum = 0;
            for (int i = 1; i < int(path.size()); ++i) {
                assert(path[i - 1] < path[i]);
                sum += w(path[i - 1], path[i]);
            }
            assert(sum == want);
        }
    }
}

int main() {
    auto never = [](int, int) { assert(false); return 0; };
    assert(monge_shortest_path_exact(0, 0, never).second.empty());
    assert(monge_shortest_path_at_most(0, 1, never).second.empty());

    // 同じ頂点数を渡し、区間数と中継点数を区別する。
    vector<ll> x{0, 2, 3, 6, 8, 10};
    auto w = [&](int from, int to) {
        ll d = x.at(to) - x.at(from);
        return d * d;
    };
    auto [dist, pre] = monge_shortest_path(x.size(), w);
    assert(dist.size() == x.size() && pre.size() == x.size() && dist.back() == 22);
    auto split = monge_shortest_path_exact(x.size(), 3, w);
    assert(split.first == 34 && (split.second == vector<int>{0, 2, 3, 5}));
    for (int k : {0, 2}) {
        auto result = monge_shortest_path_at_most(x.size(), k + 1, w);
        assert(result.first == (k == 0 ? 100 : 34));
        assert(result.second.back() == int(x.size()) - 1);
    }

    // 罰金が境界をまたぐと、最適辺数が n から 1 に飛ぶ。
    for (int n = 0; n <= 12; ++n) {
        for (int c : {-7, 0, 7}) check(n, [=](int l, int r) { return 3 * (r - l) + c; });
        check(n, [](int l, int r) { return (r - l) * (r - l) + 9; });
    }

    // 長さ 1,2 の辺と非負の隣接 Monge 差分から、全ての辺のコストを作る。
    mt19937 rng(8618);
    for (int it = 0; it < 2000; ++it) {
        int n = 1 + rng() % 11;
        vector<vector<ll>> a(n + 1, vector<ll>(n + 1));
        for (int i = 1; i <= n; ++i) {
            a[i - 1][i] = int(rng() % 51) - 25;
            if (i > 1) a[i - 2][i] = int(rng() % 51) - 25;
        }
        for (int d = 3; d <= n; ++d) for (int l = 0; l + d <= n; ++l) {
            int r = l + d;
            a[l][r] = a[l + 1][r] + a[l][r - 1] - a[l + 1][r - 1] + int(rng() % 4);
        }
        check(n, [&](int l, int r) {
            assert(0 <= l && l < r && r <= n);
            return a[l][r];
        });
    }

    // 差分・罰金・罰金付き距離が 64 bit を超える場合。
    using Wide = __int128_t;
    for (ll c : {numeric_limits<ll>::min(), numeric_limits<ll>::max()}) {
        auto w = [=](int, int) { return c; };
        auto exact = monge_shortest_path_exact<Wide>(8, 5, w);
        auto limit = monge_shortest_path_at_most<Wide>(8, 5, w);
        assert(exact.first == Wide(c) * 5 && exact.second.size() == 6);
        assert(limit.first == Wide(c) * (c < 0 ? 5 : 1));
        assert(monge_shortest_path_exact(8, 1, w).second.size() == 2);
    }
    // 最適な中継点の追加コストが LLONG_MIN と LLONG_MAX の両方を取る。
    auto large = [](int, int r) {
        return r % 2 ? numeric_limits<ll>::min() : numeric_limits<ll>::max();
    };
    auto exact = monge_shortest_path_exact<Wide>(9, 5, large);
    assert(exact.first == Wide(4) * numeric_limits<ll>::min() + numeric_limits<ll>::max());
    assert((exact.second == vector<int>{0, 1, 3, 5, 7, 8}));
    // 128 bit の辺コスト、補間で辺数が飛ぶ場合、端に近い k を検査。
    for (int k : {1, 2, 3, 17, 63, 64}) {
        auto wide = [](int l, int r) { return Wide(r - l) * (r - l) << 90; };
        int d = 64 / k, extra = 64 % k;
        Wide want = (Wide(k - extra) * d * d + Wide(extra) * (d + 1) * (d + 1)) << 90;
        assert(monge_shortest_path_exact<Wide>(65, k, wide).first == want);
        assert(monge_shortest_path_at_most<Wide>(65, k, wide).first == want);
        auto sq = [](int l, int r) { return (r - l) * (r - l); };
        auto result = monge_shortest_path_exact(65, k, sq);
        assert(result.first == (want >> 90) && int(result.second.size()) == k + 1);
    }
    cout << "monge_edge_count PASS\n";
}
