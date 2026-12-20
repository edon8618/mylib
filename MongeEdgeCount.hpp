#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/MongeEdgeCount.md
#include "LARSCH.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <type_traits>
#include <utility>
#include <vector>

// 頂点 0..n の完全 DAG。w(l,r) は整数値の Monge コスト。
// monge_shortest_path_exact(n,k,w) はちょうど k 辺、_at_most は高々 k 辺。
// 返り値は {0 から n への最小コスト, 両端を含む頂点列}。解なしなら頂点列は空。
namespace monge_k_detail {
template<class T, class W>
std::pair<T, std::vector<int>> solve(int n, int k, W& w, bool at_most) {
    using Wide = __int128_t;
    using Path = std::vector<int>;
    using Result = std::pair<T, Path>;
    static_assert(std::numeric_limits<std::decay_t<decltype(w(0, 1))>>::is_integer,
                  "Monge edge costs must be integers");
    static_assert(std::numeric_limits<T>::is_integer && std::numeric_limits<T>::is_signed,
                  "The result type must be a signed integer");
    assert(n >= 0);
    if (k < 0 || (!at_most && k > n) || (n > 0 && k == 0))
        return {std::numeric_limits<T>::max(), {}};
    if (n == 0) return {0, {0}};

    auto cost = [&](int l, int r) -> Wide { return Wide(w(l, r)); };
    auto finish = [&](Path path) -> Result {
        Wide value = 0;
        for (std::size_t i = 1; i < path.size(); ++i)
            value += cost(path[i - 1], path[i]);
        assert(std::numeric_limits<T>::lowest() <= value && value <= std::numeric_limits<T>::max());
        return {T(value), std::move(path)};
    };
    if (k == 1) return finish({0, n});

    // 左端の最適遷移元は単調。従って同値なら最少辺数の経路が得られる。
    auto run = [&](Wide penalty) {
        auto pre = monge_shortest_path<Wide>(n, [&](int l, int r) {
            return cost(l, r) + penalty;
        }).second;
        Path path;
        for (int v = n; v != -1; v = pre[v]) path.push_back(v);
        std::reverse(path.begin(), path.end());
        return path;
    };

    // q は k 辺より長い側、p は短い側。f(t) はちょうど t 辺の最小コスト。
    Path q;
    Wide lo = 0;
    if (at_most) {
        q = run(0);
        if (q.size() - 1 <= std::size_t(k)) return finish(std::move(q));
    } else {
        q.resize(std::size_t(n) + 1);
        std::iota(q.begin(), q.end(), 0);
        if (k == n) return finish(std::move(q));
    }

    // 1 区間を 2 分したときの節約額。端の差分から探索範囲を決める。
    auto saving = [&](int l, int m, int r) {
        return cost(l, r) - cost(l, m) - cost(m, r);
    };
    Wide hi = saving(0, 1, n); // f(1) - f(2)
    if (!at_most) lo = saving(0, 1, 2) - 1; // f(n-1) - f(n) - 1
    for (int j = 2; j < n; ++j) {
        hi = std::max(hi, saving(0, j, n));
        if (!at_most) lo = std::min(lo, saving(j - 1, j, j + 1) - 1);
    }
    Path p{0, n};
    while (hi - lo > 1) {
        Wide mid = lo + (hi - lo) / 2;
        Path path = run(mid);
        int edges = int(path.size() - 1);
        if (edges == k) return finish(std::move(path));
        if (edges > k) {
            lo = mid;
            q = std::move(path);
        } else {
            hi = mid;
            p = std::move(path);
        }
    }

    // 整数の凸列なので、lo で最少辺数の q も hi = lo+1 で最適。
    // q の接頭辞を d 辺長く取り、入れ子の辺で p の接尾辞につなぐ。
    int d = k - int(p.size() - 1);
    int i = 1;
    while (p[i] < q[i + d]) ++i;
    q.resize(i + d);
    q.insert(q.end(), p.begin() + i, p.end());
    return finish(std::move(q));
}
} // namespace monge_k_detail

template<class T = long long, class W>
std::pair<T, std::vector<int>> monge_shortest_path_exact(int n, int k, W&& w) {
    return monge_k_detail::solve<T>(n, k, w, false);
}

template<class T = long long, class W>
std::pair<T, std::vector<int>> monge_shortest_path_at_most(int n, int k, W&& w) {
    return monge_k_detail::solve<T>(n, k, w, true);
}
