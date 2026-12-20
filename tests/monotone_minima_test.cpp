#include "../MonotoneMinima.hpp"
#include <iostream>
#include <random>

using namespace std;

template<class Compare>
void check(const vector<vector<int>>& a, Compare comp) {
    int h = int(a.size()), w = int(a[0].size());
    auto cost = [&](int i, int j) { return a.at(i).at(j); };
    vector<int> want;
    for (auto& row : a) {
        want.push_back(int(min_element(row.begin(), row.end(), comp) - row.begin()));
    }
    if (!is_sorted(want.begin(), want.end())) return;
    assert(monotone_minima(h, w, cost, comp) == want);
    // 全ての 2 行 2 列で、右列が厳密に優れる行の後に左列が復活しないか調べる。
    for (int l = 0; l < w; ++l) for (int r = l + 1; r < w; ++r) {
        bool right = false;
        for (int i = 0; i < h; ++i) {
            if (comp(cost(i, r), cost(i, l))) right = true;
            else if (right) return;
        }
    }
    assert(smawk(h, w, cost, comp) == want);
}

int main() {
    auto never = [](int, int) { assert(false); return 0; };
    for (int n : {0, 1, 10}) {
        assert(monotone_minima(0, n, never).empty());
        assert(smawk(0, n, never).empty());
        assert(monotone_minima(n, 0, never) == vector<int>(n, -1));
        assert(smawk(n, 0, never) == vector<int>(n, -1));
    }

    // 同値を含む小行列を列挙。Monge 性を仮定せず、各手法の前提だけを確認する。
    for (int h = 1; h <= 4; ++h) for (int w = 1; w <= 4; ++w) {
        if (h * w > 9) continue;
        vector<vector<int>> a(h, vector<int>(w));
        int count = 1;
        for (int i = 0; i < h * w; ++i) count *= 3;
        for (int mask = 0; mask < count; ++mask) {
            int x = mask;
            for (auto& row : a) for (int& v : row) v = x % 3, x /= 3;
            check(a, less<>{});
            check(a, greater<>{});
        }
    }

    // 参照を返す場合と、比較対象をコピーできない場合。
    struct Item {
        int x;
        Item() = default;
        Item(const Item&) = delete;
    };
    Item a[4];
    for (int i = 0; i < 4; ++i) a[i].x = (i - 2) * (i - 2);
    auto ref = [&](int, int j) -> const Item& { return a[j]; };
    auto cmp = [](const Item& x, const Item& y) { return x.x < y.x; };
    for (int h : {1, 3, 4, 8, 17, 1000}) {
        assert(monotone_minima(h, 4, ref, cmp) == vector<int>(h, 2));
        assert(smawk(h, 4, ref, cmp) == vector<int>(h, 2));
    }

    // 横長の行列では、数値の最良値を何度も計算しない。
    int calls = 0;
    auto single = [&](int, int j) { ++calls; return j; };
    assert(monotone_minima(1, 10000, single)[0] == 0);
    assert(calls <= 10000);

    mt19937 rng(3896);
    for (int it = 0; it < 1000; ++it) {
        int h = 1 + rng() % 100, w = 1 + rng() % 100;
        vector<int> x(h), y(w), dp(w);
        for (int& v : x) v = rng() % 25;
        for (int& v : y) v = rng() % 25;
        for (int& v : dp) v = rng() % 50;
        sort(x.begin(), x.end());
        sort(y.begin(), y.end());
        auto cost = [&](int i, int j) {
            int d = x[i] - y[j];
            return dp[j] + d * d;
        };
        vector<int> want(h);
        for (int i = 0; i < h; ++i) for (int j = 1; j < w; ++j) {
            if (cost(i, j) < cost(i, want[i])) want[i] = j;
        }
        assert(monotone_minima(h, w, cost) == want);
        assert(smawk(h, w, cost) == want);
    }

    // 有効な列が各行で増える区間 DP。区間を分割するコストを変えて確認する。
    for (int n : {1, 2, 17, 64, 101}) {
        for (int penalty : {0, 7, 100000}) {
            vector<int> dp(n + 1), want(n);
            for (int i = 0; i <= n; ++i) dp[i] = i * i;
            for (int k = 0; k < 8; ++k) {
                auto cost = [&](int i, int j) {
                    if (i < j) return 1000000000;
                    int d = i + 1 - j;
                    return dp[j] + d * d + (j == 0 ? 0 : penalty);
                };
                for (int i = 0; i < n; ++i) {
                    want[i] = 0;
                    for (int j = 1; j <= i; ++j) {
                        if (cost(i, j) < cost(i, want[i])) want[i] = j;
                    }
                }
                assert(monotone_minima(n, n, cost) == want);
                assert(smawk(n, n, cost) == want);
                for (int i = n - 1; i >= 0; --i) dp[i + 1] = cost(i, want[i]);
            }
        }
    }

    for (int w : {1, 200000}) {
        int h = 200000;
        long long calls = 0;
        auto cost = [&](int i, int j) {
            ++calls;
            long long d = i - j;
            return d * d;
        };
        auto opt = smawk(h, w, cost);
        assert(calls <= 12LL * (h + w));
        for (int i = 0; i < h; ++i) assert(opt[i] == min(i, w - 1));
    }
    cout << "monotone_minima and smawk PASS\n";
}
