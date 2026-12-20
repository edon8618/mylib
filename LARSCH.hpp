#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/LARSCH.md
#include <cassert>
#include <cstddef>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>

// 頂点 0..n の完全単調な遷移。cost(from, to) には dp[from] を含める。
// to 回目 (1..n) の get_argmin() は 0 <= from < to の最適な from を返す。
// 先の遷移先を評価することがあるが、遷移元は確定済みの頂点に限る。合計 O(n)。
template<class Cost, class Compare = std::less<>>
class LARSCH {
    struct Level {
        std::vector<int> cols; // 元の列番号。親の Reduce のスタックを兼ねる。
        int best = 0;          // 直前の行の最適列の、cols 内の位置
        int upper = 0;         // 次の行の暫定解の、cols 内の位置
    };
    int n, done = 0;
    Cost cost;
    Compare comp;
    std::vector<Level> levels;

    // 深さ d の r 行目 (1-indexed) の遷移先は頂点 r * 2^d。
    // 値が同じなら左の列を残す。返り値は元の列番号。
    int solve(int d, int r) {
        auto& cur = levels[d];
        const auto& cols = cur.cols;
        int step = 1 << d;
        int h = n / step;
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
        : n(n), cost(std::move(cost)), comp(std::move(comp)) {
        assert(n >= 0);
        for (int h = n; h > 0; h /= 2) levels.emplace_back().cols.reserve(h);
        if (n > 0) {
            auto& cols = levels[0].cols;
            cols.resize(n);
            std::iota(cols.begin(), cols.end(), 0);
        }
    }

    int get_argmin() {
        assert(done < n);
        return solve(0, ++done);
    }
};

// 頂点 0..n、辺コスト w(from, to) が Monge。dp[from] は内部で加算する。
// {最短距離, 最小の直前頂点} を返す。dp[0] = 0, pre[0] = -1。
template<class T = long long, class W>
std::pair<std::vector<T>, std::vector<int>> monge_shortest_path(int n, W&& w) {
    assert(n >= 0);
    std::vector<T> dp(std::size_t(n) + 1);
    std::vector<int> pre(std::size_t(n) + 1, -1);
    auto cost = [&](int from, int to) -> T {
        return dp[from] + T(w(from, to));
    };
    LARSCH solver(n, cost);
    for (int to = 1; to <= n; ++to) {
        int from = solver.get_argmin();
        pre[to] = from;
        dp[to] = cost(from, to);
    }
    return {std::move(dp), std::move(pre)};
}
