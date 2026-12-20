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
        std::vector<int> cols; // 親の Reduce のスタックを兼ねる。
        int size = 0;
        int best = 0;          // 直前の行の最適列の、cols 内の位置
        int upper = 0;         // 次の行の暫定解の、cols 内の位置
    };
    int rows, done = 0;
    Cost cost;
    Compare comp;
    std::vector<Level> levels;

    // 深さ d の r 行目 (1-indexed) の遷移先は頂点 r * 2^d。
    // 値が同じなら左の列を残す。返り値は元の列番号。
    // 最上段の列番号は 0,1,... なので配列を持たない。
    template<bool Root>
    int solve(int d, int r) {
        auto& cur = levels[d];
        auto col = [&](int i) {
            if constexpr (Root) return i;
            else return cur.cols[i];
        };
        int step = 1 << d;
        int h = rows >> d;
        int to = r * step;

        if (r % 2 == 0) {
            // 前回は末尾の列だけ使えなかった。暫定解と新しい列を比較する。
            int p = cur.upper;
            if (comp(cost(col(r - 1), to), cost(col(p), to))) p = r - 1;
            cur.best = p;
            return col(p);
        }

        int bound = col(r - 1); // 対になる次の行がなければ右端まで調べる。
        if (r < h) {
            auto& child = levels[d + 1];
            auto& st = child.cols;
            int len = child.size;
            int fixed = r / 2;
            // 子の確定済みの先頭 fixed 列を残し、新たに使える列だけ追加する。
            auto push = [&](int j) {
                while (len > fixed) {
                    int next_to = 2 * step * len;
                    if (!comp(cost(j, next_to), cost(st[len - 1], next_to))) break;
                    --len;
                }
                if (len < h / 2) st[len++] = j;
            };
            if (r > 1) push(col(r - 2));
            push(col(r - 1));
            child.size = len;
            bound = solve<false>(d + 1, fixed + 1);
        }

        // 前の行の最適列から、次の行の暫定解までを両端込みで走査する。
        int best = cur.best, p = best;
        while (col(p) < bound) {
            assert(p + 1 < r);
            ++p;
            if (comp(cost(col(p), to), cost(col(best), to))) best = p;
        }
        assert(col(p) == bound);
        cur.upper = p;
        cur.best = best;
        return col(best);
    }

public:
    LARSCH(int n, Cost cost, Compare comp = {})
        : rows(n > 0 ? n - 1 : 0), cost(std::move(cost)), comp(std::move(comp)) {
        assert(n >= 0);
        for (int h = rows; h > 0; h /= 2) {
            auto& level = levels.emplace_back();
            if (h != rows) level.cols.resize(h);
        }
    }

    int get_argmin() {
        assert(done < rows);
        return solve<true>(0, ++done);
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
    using Edge = std::decay_t<decltype(w(0, 1))>;
    constexpr bool interpolate = std::numeric_limits<Edge>::digits <= 64;
    static_assert(std::numeric_limits<Edge>::is_integer,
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
    if (k == 1 || last == 1) return finish({0, last});

    if (k == 2 && interpolate) {
        int best = 1;
        Wide val = cost(0, 1) + cost(1, last);
        for (int j = 2; j < last; ++j) {
            Wide v = cost(0, j) + cost(j, last);
            if (v < val) best = j, val = v;
        }
        if (at_most && cost(0, last) <= val) return finish({0, last});
        return finish({0, best, last});
    }

    Path q;
    if (!at_most) {
        q.resize(n);
        std::iota(q.begin(), q.end(), 0);
        if (k == last) return finish(std::move(q));
    }

    // 左端の最適遷移元は単調。従って同値なら最少辺数の経路が得られる。
    // 探索中は配列を再利用する。64 bit 以下の辺なら共通の罰金は遷移確定後に足せる。
    std::vector<Wide> dp(n);
    std::vector<int> pre(n, -1);
    auto run = [&](Wide penalty) {
        auto eval = [&](int l, int r) {
            if constexpr (interpolate) return dp[l] + cost(l, r);
            else return dp[l] + (cost(l, r) + penalty);
        };
        LARSCH solver(n, eval);
        for (int r = 1; r < n; ++r) {
            int l = solver.get_argmin();
            pre[r] = l;
            dp[r] = eval(l, r);
            if constexpr (interpolate) dp[r] += penalty;
        }
        Path path;
        for (int v = last; v != -1; v = pre[v]) path.push_back(v);
        std::reverse(path.begin(), path.end());
        return path;
    };

    // q は k 辺より長い側、p は短い側。f(t) はちょうど t 辺の最小コスト。
    Wide lo = 0, q_cost = 0;
    if (at_most) {
        q = run(0);
        q_cost = dp.back();
        if (q.size() - 1 <= std::size_t(k)) return finish(std::move(q));
    }

    // 1 区間を 2 分したときの節約額。端の差分から探索範囲を決める。
    Wide p_cost = cost(0, last);
    Wide hi = p_cost - cost(0, 1) - cost(1, last);
    for (int j = 2; j < last; ++j)
        hi = std::max(hi, p_cost - cost(0, j) - cost(j, last));
    if (!at_most) {
        Wide prev = cost(0, 1);
        q_cost = prev;
        for (int j = 1; j < last; ++j) {
            Wide next = cost(j, j + 1);
            Wide delta = cost(j - 1, j + 1) - prev - next - 1;
            if (j == 1 || delta < lo) lo = delta;
            if constexpr (interpolate) q_cost += next;
            prev = next;
        }
    }
    Path p{0, last};
    // 辺数が離れている間は p, q の罰金付きコストの交点を試す。
    // 近づいたら辺数を線形補間する。試行回数を制限し、以降は二分探索。
    // 64 bit を超える辺は補間の積・差が Wide に収まるとは限らない。
    int trials = 0;
    while (hi - lo > 1) {
        Wide mid = lo + (hi - lo) / 2;
        if (interpolate && ++trials <= 16) {
            Wide span = q.size() - p.size();
            if (span < Wide(p.size())) {
                mid = lo + (hi - lo) * (Wide(q.size()) - 1 - k) / span;
            } else {
                mid = (p_cost - q_cost) / span;
            }
            mid = std::clamp(mid, lo + 1, hi - 1);
        }
        Path path = run(mid);
        int edges = int(path.size() - 1);
        if (edges == k) return finish(std::move(path));
        Wide value = 0;
        if constexpr (interpolate) value = dp.back() - mid * edges;
        if (edges > k) {
            lo = mid;
            q_cost = value;
            q = std::move(path);
        } else {
            hi = mid;
            p_cost = value;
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
