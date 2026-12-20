---
title: Monotone Minima・SMAWK
documentation_of: //MonotoneMinima.hpp
library_category: flow/optimization
---

行列の各行について、最小値を取る一番左の列番号を求めます。行列は関数 `cost(i,j)` で与えます。最適列の単調性が分かるときは `monotone_minima`、完全単調性まで分かるときは `smawk` が使えます。

```cpp
#include "MonotoneMinima.hpp"
#include <cassert>

int main() {
    int a[4][3] = {{3, 5, 8}, {9, 8, 9}, {15, 11, 10}, {21, 14, 11}};
    auto cost = [&](int i, int j) { return a[i][j]; };
    auto opt = smawk(4, 3, cost);
    assert((opt == std::vector<int>{0, 1, 2, 2}));
    assert(opt == monotone_minima(4, 3, cost));
    assert(cost(2, opt[2]) == 10);
}
```

行数を $h$、列数を $w$ とし、要素の評価と比較は定数時間とします。

| 操作 | 内容・返り値 | 時間計算量 |
| --- | --- | --- |
| `monotone_minima(h,w,cost,comp = std::less<>{})` | 各行の最適列を `std::vector<int>` で返します。最適列の広義単調増加が必要です。 | $$O(h+w\log(h+1))$$ |
| `smawk(h,w,cost,comp = std::less<>{})` | 同じ形式で最適列を返します。完全単調性が必要です。 | $$O(h+w)$$ |

## 引数と同値の扱い

- `h,w` は非負の `int` で、添字は 0 始まりです。返り値 `opt` の長さは `h` です。`h == 0` では空、`w == 0` では全要素が `-1` となり、どちらも `cost` を呼びません。
- `cost(i,j)` は行 $0\le i<h$、列 $0\le j<w$ の値を返します。呼び出し順序は未規定です。同じ位置の値は計算中に変えないでください。
- `comp(x,y)` は $x$ を $y$ より優先するときに真を返す狭義弱順序です。同値なら小さい列番号を選びます。最大化には第 4 引数に `std::greater<>{}` を渡します。
- 最適値は `cost(i,opt[i])` で取得できます。列数が 0 の場合はこの式を評価できません。

## どちらを使うか

`monotone_minima` では、行が下に進むと最適列が同じ位置にとどまるか右に進むことが必要です。`smawk` では、行や列の順序を保って任意に間引いてもこの性質が必要です。これを完全単調性と呼びます。

最小化では、任意の $i<i'$ と $j<j'$ について次を示せば完全単調です。

$$
A_{i,j} > A_{i,j'} \implies A_{i',j} > A_{i',j'}
$$

ここで $A_{i,j}=\mathrm{cost}(i,j)$ です。右の列がある行で厳密に小さくなったら、それ以降も厳密に小さいことを表します。Monge 行列はこの条件を満たします。最大化では不等号を逆にし、左端の最大列について同様の条件を確認します。前提条件は関数内で検査しません。

## 区間分割 DP の 1 層を計算する

前の層の `dp` が確定していて、区間 $[j,r)$ のコストが $(r-j)^2$ の例です。行を $i=r-1$、列を $j$ とすると、使える列は $0\le j\le i$ です。

```cpp
#include "MonotoneMinima.hpp"
#include <cassert>

int main() {
    constexpr long long inf = 1LL << 60;
    int n = 4;
    std::vector<long long> dp{0, 1, 4, 9, 16}, ndp(n + 1);
    auto cost = [&](int i, int j) {
        if (j > i) return inf;
        long long len = i + 1 - j;
        return dp[j] + len * len;
    };
    auto opt = smawk(n, n, cost);
    for (int i = 0; i < n; ++i) ndp[i + 1] = cost(i, opt[i]);
    assert((opt == std::vector<int>{0, 1, 1, 2}));
    assert((ndp == std::vector<long long>{0, 1, 2, 5, 8}));
}
```

各行の右側にある無効な列には、全ての有効な値より大きい共通の値を返します。上の例では一度有効になった列は下の行でも有効なので、右の列が厳密に小さくなった後の大小関係を保てます。任意の位置を無効にする場合は、埋めた後の行列で条件を確認してください。

同じ層でこれから確定する値を参照する逐次 DP には、そのまま使えません。

## 計算量と依存関係

- `monotone_minima` は中央の行を解いて上下の探索範囲を絞ります。返り値を除く補助空間は $O(\log(h+1))$ です。
- `smawk` は列数が行数を超える段だけスタックで列を絞り、1 行おきに再帰します。残りの行は前後の最適列の間を走査します。初期の列番号と各段の行番号は計算で求めるため、補助空間は $O(h)$ です。
- C++17 以降で使用できます。依存先は標準ライブラリのみです。
