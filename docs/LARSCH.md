---
title: LARSCH・Monge 最短路
documentation_of: //LARSCH.hpp
library_category: flow/optimization
---

頂点 $0,\ldots,n$ の間に $l<r$ のとき辺 $l\to r$ があり、そのコスト $w(l,r)$ が Monge 性を満たすとき、頂点 0 からの最短距離と直前の頂点を線形時間で求めます。遷移を 1 回ずつ確定したい場合は `LARSCH` を直接使えます。

どちらも引数は **`(from, to)`** の順で、頂点番号をそのまま使います。`monge_shortest_path` には辺のコストだけを渡します。`LARSCH` を直接使う場合は、`dp[from]` を含む比較対象の値を返します。

```cpp
#include "LARSCH.hpp"
#include <cassert>

int main() {
    auto w = [](int from, int to) {
        long long d = to - from;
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
| `LARSCH(n,cost,comp = std::less<>{})` | 遷移先を頂点 1 から順に処理するオブジェクトを作ります。 | $$O(n)$$ |
| `solver.get_argmin()` | 次の頂点への最適な遷移元を `int` で返します。同値なら最小の頂点番号を選びます。 | 全 $$n$$ 回で $$O(n)$$ |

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

## 頂点ごとに値を確定する

上の例と同じ DP を、`cost(from, to)` で比較する値を指定して計算します。`get_argmin()` が返すのは `from` です。次の呼び出しまでに `dp[to]` を確定してください。

```cpp
#include "LARSCH.hpp"
#include <cassert>

int main() {
    int n = 6;
    std::vector<long long> dp(n + 1);
    std::vector<int> pre(n + 1, -1);
    auto cost = [&](int from, int to) {
        long long d = to - from;
        return dp[from] + d * d + 9;
    };
    LARSCH solver(n, cost);
    for (int to = 1; to <= n; ++to) {
        int from = solver.get_argmin();
        pre[to] = from;
        dp[to] = cost(from, to);
    }
    assert(dp[5] == 31 && pre[5] == 2);
    assert(dp[6] == 36 && pre[6] == 3 && pre[3] == 0);
}
```

1 回目は頂点 1 への遷移元 0 を返します。$k$ 回目は頂点 $k$ に対する最適な遷移元を $0,\ldots,k-1$ から選びます。内部での `cost(from, to)` の呼び出しは `0 <= from < k <= to <= n` を満たします。**遷移先は先読みしますが、遷移元は確定済みの頂点に限ります。** 一度使えるようになった遷移元の値は以後変更しないでください。

- `get_argmin()` は最大 $n$ 回呼べます。`n == 0` の場合は呼べません。初めから計算し直すときはオブジェクトを作り直します。
- `comp(x,y)` は $x$ を $y$ より優先するときに真となる狭義弱順序です。最大化には `std::greater<>{}` を渡します。比較で同値なら遷移元の頂点番号が小さい方を採用します。
- `cost` と `comp` は値で保持します。参照キャプチャした変数は最後の呼び出しまで有効にしてください。

## 完全単調性の条件

最小化では、任意の $0\le a<b<c<d\le n$ について次が必要です。

$$
\mathrm{cost}(a,c)>\mathrm{cost}(b,c)
\implies
\mathrm{cost}(a,d)>\mathrm{cost}(b,d)
$$

つまり、頂点 $c$ への遷移で $b$ の方が $a$ より安ければ、それ以降の頂点でも $b$ の方が安くなります。最大化では不等号が逆になります。完全単調性や Monge 性は実行時に検査しません。

最短路では `cost(from, to) = dp[from] + w(from, to)` です。Monge 不等式では遷移元ごとの定数が相殺されるため、上の条件が成立します。

## 行列で使う場合

0 始まりの下三角行列 `A[row][col]` を扱う場合は `cost(from, to)` で `A[to - 1][from]` を返します。最適列の単調性だけでは使えません。遷移元の値が全て確定済みの長方形行列には [Monotone Minima・SMAWK](MonotoneMinima.md) も使えます。

## 計算量と依存関係

各再帰段で 1 行おきに暫定解を求め、残りの行では前後の最適列の間を走査します。子に渡す列をスタックで絞り、各段の行数が半減するため、全体で時間・空間ともに $O(n)$ です。1 回の問い合わせの時間は一定とは限りません。C++17 以降で、標準ライブラリのみを使います。
