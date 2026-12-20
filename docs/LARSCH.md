---
title: LARSCH・Monge 最短路
documentation_of: //LARSCH.hpp
library_category: flow/optimization
---

頂点 $0,\ldots,n$ の間に $l<r$ のとき辺 $l\to r$ があり、そのコスト $w(l,r)$ が Monge 性を満たすとき、頂点 0 からの最短距離と直前の頂点を線形時間で求めます。遷移を 1 回ずつ確定したい場合は `LARSCH` を直接使えます。

```cpp
#include "LARSCH.hpp"
#include <cassert>

int main() {
    auto w = [](int l, int r) {
        long long d = r - l;
        return d * d + 9;
    };
    auto [dp, pre] = monge_shortest_path(6, w);
    assert(dp[5] == 31 && pre[5] == 2); // 2 と 3 が同値
    assert(dp[6] == 36 && pre[6] == 3 && pre[3] == 0);
}
```

$n$ は遷移先の個数です。コストの評価、比較、加算を定数時間とします。

| 操作 | 内容・返り値 | 時間計算量 |
| --- | --- | --- |
| `monge_shortest_path<T = long long>(n,w)` | 距離と直前の頂点を `std::pair<std::vector<T>, std::vector<int>>` で返します。 | $$O(n)$$ |
| `LARSCH(n,cost,comp = std::less<>{})` | 下三角行列の行を順に処理するオブジェクトを作ります。 | $$O(n)$$ |
| `solver.get_argmin()` | 次の行の最適列を `int` で返します。同値なら一番左を選びます。 | 全 $$n$$ 回で $$O(n)$$ |

## Monge 最短路

`n` は非負の `int` です。`w(l,r)` は $0\le l<r\le n$ の全ての組で定義し、任意の $0\le a<b<c<d\le n$ について次を満たすようにします。

$$
w(a,c)+w(b,d)\le w(a,d)+w(b,c)
$$

負の辺も使えます。辺のコストと距離の和が型 `T` に収まり、コストを計算する途中でもオーバーフローしないようにしてください。距離の型を広げるには `monge_shortest_path<__int128_t>(n,w)` のように指定します。

返り値の両方の長さは $n+1$ です。`dp[0] = 0`、`pre[0] = -1` で、`n == 0` ならこの 1 要素だけを返します。各 $r>0$ について

$$
dp[r]=\min_{0\le l<r}\bigl(dp[l]+w(l,r)\bigr)
$$

を満たし、`pre[r]` は最小値を達成する最小の $l$ です。終点から `pre` を 0 までたどり、順序を反転すると経路を復元できます。辺数には制限がありません。

## 行ごとに値を確定する

`LARSCH` の行と列は 0 始まりです。行 $i$ が遷移先 $i+1$、列 $j$ が遷移元 $j$ に対応します。上の例と同じ DP を 1 行ずつ計算できます。

```cpp
#include "LARSCH.hpp"
#include <cassert>

int main() {
    int n = 6;
    std::vector<long long> dp(n + 1);
    auto cost = [&](int i, int j) {
        long long d = i + 1 - j;
        return dp[j] + d * d + 9;
    };
    LARSCH solver(n, cost);
    for (int i = 0; i < n; ++i) {
        int j = solver.get_argmin();
        dp[i + 1] = cost(i, j);
    }
    assert(dp[6] == 36);
}
```

0 始まりで $k$ 回目の呼び出しは、行 $k$ の列 $0,\ldots,k$ の中から最適列を選びます。内部では $0\le j\le k\le i<n$ の範囲で `cost(i,j)` を評価します。**先の行を評価することはありますが、列は $k$ までしか読みません。** 呼び出し前に列 $k$ を使えるようにし、確定した列の値は以後変更しないでください。

- `get_argmin()` は最大 $n$ 回呼べます。`n == 0` の場合は呼べません。初めから計算し直すときはオブジェクトを作り直します。
- `comp(x,y)` は $x$ を $y$ より優先するときに真となる狭義弱順序です。最大化には `std::greater<>{}` を渡します。比較で同値なら列番号が小さい方を採用します。
- `cost` と `comp` は値で保持します。参照キャプチャした変数は最後の呼び出しまで有効にしてください。

## 完全単調性の条件

$A(i,j)=\mathrm{cost}(i,j)$ とします。最小化では、任意の $0\le a<b\le i<i'<n$ について次が必要です。

$$
A(i,a)>A(i,b)\implies A(i',a)>A(i',b)
$$

最大化では不等号が逆になります。完全単調性や Monge 性は実行時に検査しません。最左最小列の単調性だけでは使えません。

最短路では $A(i,j)=dp[j]+w(j,i+1)$ です。Monge 不等式では各列の定数 $dp[j]$ が相殺されるので、上の条件が成立します。遷移元の値が全て確定済みの長方形行列には [Monotone Minima・SMAWK](MonotoneMinima.md) も使えます。

## 計算量と依存関係

各再帰段で 1 行おきに暫定解を求め、残りの行では前後の最適列の間を走査します。子に渡す列をスタックで絞り、各段の行数が半減するため、全体で時間・空間ともに $O(n)$ です。1 回の問い合わせの時間は一定とは限りません。C++17 以降で、標準ライブラリのみを使います。
