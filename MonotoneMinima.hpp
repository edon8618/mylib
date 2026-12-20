#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/MonotoneMinima.md
#include <algorithm>
#include <cassert>
#include <functional>
#include <numeric>
#include <vector>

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
        int m = l + (r - l) / 2;
        int p = a;
        for (int j = a + 1; j < b; ++j) {
            if (comp(cost(m, j), cost(m, p))) p = j;
        }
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

    using Indices = std::vector<int>;
    auto dfs = [&](auto&& self, const Indices& rows, const Indices& cols) -> void {
        // Reduce: st[k] が最適になり得るのは rows[k] 以降。
        Indices st;
        st.reserve(std::min(rows.size(), cols.size()));
        for (int j : cols) {
            while (!st.empty()) {
                int i = rows[st.size() - 1];
                if (!comp(cost(i, j), cost(i, st.back()))) break;
                st.pop_back();
            }
            if (st.size() < rows.size()) st.push_back(j);
        }

        // 現在の行リストの 1,3,5,... 番目を解く（0-indexed）。
        Indices odd;
        odd.reserve(rows.size() / 2);
        for (std::size_t k = 1; k < rows.size(); k += 2) odd.push_back(rows[k]);
        if (!odd.empty()) self(self, odd, st);

        // 残りは前後の確定列の間だけ走査する。両端も候補に含む。
        std::size_t p = 0;
        for (std::size_t k = 0; k < rows.size(); k += 2) {
            int i = rows[k];
            int end_col = k + 1 < rows.size() ? opt[rows[k + 1]] : st.back();
            int best = st[p];
            while (st[p] != end_col) {
                ++p;
                if (comp(cost(i, st[p]), cost(i, best))) best = st[p];
            }
            opt[i] = best;
        }
    };

    Indices rows(h), cols(w);
    std::iota(rows.begin(), rows.end(), 0);
    std::iota(cols.begin(), cols.end(), 0);
    dfs(dfs, rows, cols);
    return opt;
}
