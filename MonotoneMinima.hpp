#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/MonotoneMinima.md
#include <algorithm>
#include <cassert>
#include <functional>
#include <type_traits>
#include <vector>

namespace monotone_minima_detail {
// col(p) から end_col まで走査し、p は次の行の探索開始位置に残す。
template<class F, class Compare, class Column>
int scan(int i, int& p, int end_col, F& cost, Compare& comp, Column col) {
    int best = col(p);
    if (best == end_col) return best;
    // 数値を値で返す場合は最良値を保持し、同じ要素の再評価を避ける。
    using Value = decltype(cost(i, best));
    if constexpr (std::is_arithmetic_v<Value>) {
        auto val = cost(i, best);
        while (col(p) < end_col) {
            int j = col(++p);
            auto v = cost(i, j);
            if (comp(Value(v), Value(val))) best = j, val = v;
        }
    } else {
        while (col(p) < end_col) {
            int j = col(++p);
            if (comp(cost(i, j), cost(i, best))) best = j;
        }
    }
    return best;
}
} // namespace monotone_minima_detail

// cost(row, col) の各行の最左最小列を返す。最大化は第4引数に std::greater<>{}。
// h,w >= 0。w == 0 では全要素 -1。どちらも行の評価順は保証しない。

// 最左最小列が広義単調増加。O(h + w log(h+1))。
template<class F, class Compare = std::less<>>
std::vector<int> monotone_minima(int h, int w, F&& cost, Compare comp = {}) {
    assert(h >= 0 && w >= 0);
    std::vector<int> opt(h, -1);
    if (h == 0 || w == 0) return opt;

    // 行 [l,r) の最適列は [a,b) にある。
    auto dfs = [&](auto&& self, int l, int r, int a, int b) -> void {
        if (l == r) return;
        if (b - a == 1) {
            std::fill(opt.begin() + l, opt.begin() + r, a);
            return;
        }
        int m = l + (r - l) / 2;
        int pos = a;
        int p = monotone_minima_detail::scan(m, pos, b - 1, cost, comp, [](int j) { return j; });
        opt[m] = p;
        self(self, l, m, a, p + 1);
        self(self, m + 1, r, p, b);
    };
    dfs(dfs, 0, h, 0, w);
    return opt;
}

// 任意の部分行列でも最左最小列が広義単調増加（完全単調）。O(h+w)。
template<class F, class Compare = std::less<>>
std::vector<int> smawk(int h, int w, F&& cost, Compare comp = {}) {
    assert(h >= 0 && w >= 0);
    std::vector<int> opt(h, -1);
    if (h == 0 || w == 0) return opt;

    // 各段の行は step-1, 2*step-1, ...。初期の列番号も暗黙に扱う。
    auto dfs = [&](auto&& self, int step, const int* cols, int len) -> void {
        int rows = h / step;
        std::vector<int> st;
        // 行数以下なら列を削らず再利用しても、各段の走査は線形で済む。
        if (len > rows) {
            st.resize(rows);
            int top = 0;
            for (int j = 0; j < len; ++j) {
                int col = cols ? cols[j] : j;
                while (top) {
                    int i = top * step - 1;
                    if (!comp(cost(i, col), cost(i, st[top - 1]))) break;
                    --top;
                }
                if (top < rows) st[top++] = col;
            }
            cols = st.data();
            len = top;
        }
        if (len == 1) {
            int col = cols ? cols[0] : 0;
            for (int k = 0; k < rows; ++k) opt[(k + 1) * step - 1] = col;
            return;
        }

        self(self, step * 2, cols, len);

        // 残りの行は前後の最適列の間だけ走査する。
        auto scan = [&](auto col) {
            int p = 0;
            for (int k = 0; k < rows - rows / 2; ++k) {
                int i = (2 * k + 1) * step - 1;
                int end_col = k < rows / 2 ? opt[i + step] : col(len - 1);
                opt[i] = monotone_minima_detail::scan(i, p, end_col, cost, comp, col);
            }
        };
        if (cols) scan([&](int p) { return cols[p]; });
        else scan([](int p) { return p; });
    };
    dfs(dfs, 1, nullptr, w);
    return opt;
}
