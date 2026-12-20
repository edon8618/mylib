#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/MongeShortestPath.md
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <type_traits>
#include <utility>
#include <vector>

// 頂点 0..n-1 の完全単調な遷移。cost(from, to) には dp[from] を含める。
// to 回目 (1..n-1) の get_argmin() は 0 <= from < to の最適な from を返す。
// 先の遷移先を評価することがあるが、遷移元は確定済みの頂点に限る。合計 O(n)。
template<class Cost, class Compare = std::less<>>
class LARSCH {
    struct Level {
        std::vector<int> cols; // 元の列番号。親の Reduce のスタックを兼ねる。
        int best = 0;          // 直前の行の最適列の、cols 内の位置
        int upper = 0;         // 次の行の暫定解の、cols 内の位置
    };
    int rows, done = 0;
    Cost cost;
    Compare comp;
    std::vector<Level> levels;

    // 深さ d の r 行目 (1-indexed) の遷移先は頂点 r * 2^d。
    // 値が同じなら左の列を残す。返り値は元の列番号。
    int solve(int d, int r) {
        auto& cur = levels[d];
        const auto& cols = cur.cols;
        int step = 1 << d;
        int h = rows / step;
        int to = r * step;

        if (r % 2 == 0) {
            // 前回は末尾の列だけ使えなかった。暫定解と新しい列を比較する。
            int p = cur.upper;
            if (comp(cost(cols[r - 1], to), cost(cols[p], to))) p = r - 1;
            cur.best = p;
            return cols[p];
        }

        int bound = cols[r - 1]; // 対になる次の行がなければ右端まで調べる。
        if (r < h) {
            auto& st = levels[d + 1].cols;
            int fixed = r / 2;
            // 子の確定済みの先頭 fixed 列を残し、新たに使える列だけ追加する。
            auto push = [&](int j) {
                while (int(st.size()) > fixed) {
                    int next_to = 2 * step * int(st.size());
                    if (!comp(cost(j, next_to), cost(st.back(), next_to))) break;
                    st.pop_back();
                }
                if (int(st.size()) < h / 2) st.push_back(j);
            };
            if (r > 1) push(cols[r - 2]);
            push(cols[r - 1]);
            bound = solve(d + 1, fixed + 1);
        }

        // 前の行の最適列から、次の行の暫定解までを両端込みで走査する。
        int p = cur.best;
        while (cols[p] < bound) {
            assert(p + 1 < r);
            ++p;
            if (comp(cost(cols[p], to), cost(cols[cur.best], to))) cur.best = p;
        }
        assert(cols[p] == bound);
        cur.upper = p;
        return cols[cur.best];
    }

public:
    LARSCH(int n, Cost cost, Compare comp = {})
        : rows(n > 0 ? n - 1 : 0), cost(std::move(cost)), comp(std::move(comp)) {
        assert(n >= 0);
        for (int h = rows; h > 0; h /= 2) levels.emplace_back().cols.reserve(h);
        if (rows > 0) {
            auto& cols = levels[0].cols;
            cols.resize(rows);
            std::iota(cols.begin(), cols.end(), 0);
        }
    }

    int get_argmin() {
        assert(done < rows);
        return solve(0, ++done);
    }
};

// 頂点 0..n-1、辺コスト w(from, to) が Monge。dp[from] は内部で加算する。
// {最短距離, 最小の直前頂点} を返す。dp[0] = 0, pre[0] = -1。
template<class T = long long, class W>
std::pair<std::vector<T>, std::vector<int>> monge_shortest_path(int n, W&& w) {
    assert(n >= 0);
    std::vector<T> dp(n);
    std::vector<int> pre(n, -1);
    auto cost = [&](int from, int to) -> T {
        return dp[from] + T(w(from, to));
    };
    LARSCH solver(n, cost);
    for (int to = 1; to < n; ++to) {
        int from = solver.get_argmin();
        pre[to] = from;
        dp[to] = cost(from, to);
    }
    return {std::move(dp), std::move(pre)};
}

// 頂点 0..n-1 の完全 DAG。w(from,to) は整数値の Monge コスト。
// monge_shortest_path_exact(n,k,w) はちょうど k 辺、_at_most は高々 k 辺。
// 返り値は {0 から n-1 への最小コスト, 両端を含む頂点列}。解なしなら頂点列は空。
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
    const int last = n - 1;
    if (n == 0 || k < 0 || (!at_most && k > last) || (last > 0 && k == 0))
        return {std::numeric_limits<T>::max(), {}};
    if (last == 0) return {0, {0}};

    auto cost = [&](int l, int r) -> Wide { return Wide(w(l, r)); };
    auto finish = [&](Path path) -> Result {
        Wide value = 0;
        for (std::size_t i = 1; i < path.size(); ++i)
            value += cost(path[i - 1], path[i]);
        assert(std::numeric_limits<T>::lowest() <= value && value <= std::numeric_limits<T>::max());
        return {T(value), std::move(path)};
    };
    if (k == 1) return finish({0, last});

    // 左端の最適遷移元は単調。従って同値なら最少辺数の経路が得られる。
    auto run = [&](Wide penalty) {
        auto pre = monge_shortest_path<Wide>(n, [&](int l, int r) {
            return cost(l, r) + penalty;
        }).second;
        Path path;
        for (int v = last; v != -1; v = pre[v]) path.push_back(v);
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
        q.resize(n);
        std::iota(q.begin(), q.end(), 0);
        if (k == last) return finish(std::move(q));
    }

    // 1 区間を 2 分したときの節約額。端の差分から探索範囲を決める。
    auto saving = [&](int l, int m, int r) {
        return cost(l, r) - cost(l, m) - cost(m, r);
    };
    Wide hi = saving(0, 1, last); // f(1) - f(2)
    if (!at_most) lo = saving(0, 1, 2) - 1; // f(n-2) - f(n-1) - 1
    for (int j = 2; j < last; ++j) {
        hi = std::max(hi, saving(0, j, last));
        if (!at_most) lo = std::min(lo, saving(j - 1, j, j + 1) - 1);
    }
    Path p{0, last};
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
