#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/LARSCH.md
#include <cassert>
#include <cstddef>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>

// 下三角の完全単調行列。i 回目 (0-indexed) に列 i が使用可能になる。
// get_argmin() は cost(i,0..i) の最左最小列を返す。n 回で合計 O(n)。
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

    // 深さ d の r 行目 (1-indexed) は、元の行番号 r * 2^d - 1 に対応。
    // 値が同じなら左の列を残す。返り値は元の列番号。
    int solve(int d, int r) {
        auto& cur = levels[d];
        const auto& cols = cur.cols;
        int step = 1 << d;
        int h = n / step;
        int row = r * step - 1;

        if (r % 2 == 0) {
            // 前回は末尾の列だけ使えなかった。暫定解と新しい列を比較する。
            int p = cur.upper;
            if (comp(cost(row, cols[r - 1]), cost(row, cols[p]))) p = r - 1;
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
                    int i = 2 * step * int(st.size()) - 1;
                    if (!comp(cost(i, j), cost(i, st.back()))) break;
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
            if (comp(cost(row, cols[p]), cost(row, cols[cur.best]))) cur.best = p;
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

// 頂点 0..n、辺 l -> r (l < r) のコスト w(l,r) が Monge。
// {最短距離, 最小の直前頂点} を返す。dp[0] = 0, pre[0] = -1。
template<class T = long long, class W>
std::pair<std::vector<T>, std::vector<int>> monge_shortest_path(int n, W&& w) {
    assert(n >= 0);
    std::vector<T> dp(std::size_t(n) + 1);
    std::vector<int> pre(std::size_t(n) + 1, -1);
    auto cost = [&](int i, int j) -> T {
        return dp[j] + T(w(j, i + 1));
    };
    LARSCH solver(n, cost);
    for (int i = 0; i < n; ++i) {
        int j = solver.get_argmin();
        pre[i + 1] = j;
        dp[i + 1] = cost(i, j);
    }
    return {std::move(dp), std::move(pre)};
}
