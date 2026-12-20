---
title: Monge 最短路・辺数制限付き Monge 最短路・LARSCH
documentation_of: //MongeShortestPath.hpp
library_category: flow/optimization
---

どの関数も第 1 引数 `n` は **始点を含む頂点数** です。頂点は $0,\ldots,n-1$ で、$l<r$ のとき辺 $l\to r$ がある DAG を扱います。Monge 性を満たす辺コスト `w(from, to)` を渡すと、始点 0 からの最短路を求められます。

```cpp
#include "MongeShortestPath.hpp"
#include <cassert>

int main() {
    int n = 7; // 頂点 0..6
    auto w = [](int from, int to) {
        long long d = to - from;
        return d * d + 9;
    };
    auto [dp, pre] = monge_shortest_path(n, w);
    assert(dp[5] == 31 && pre[5] == 2); // 2 と 3 が同値
    assert(dp[6] == 36 && pre[6] == 3 && pre[3] == 0);

    auto [cost, path] = monge_shortest_path_exact(n, 3, w);
    assert(cost == 39 && (path == std::vector<int>{0, 2, 4, 6}));

    auto ans = monge_shortest_path_at_most(n, 3, w);
    assert(ans.first == 36); // 0 -> 3 -> 6
}
```

$n$ は頂点数、$k$ は辺数、$B$ は辺コストの絶対値の最大値です。コストの評価、演算、比較は定数時間とします。

| 操作 | 内容・返り値 | 時間計算量 |
| --- | --- | --- |
| `monge_shortest_path<T = long long>(n,w)` | 距離と直前の頂点を `std::pair<std::vector<T>, std::vector<int>>` で返します。 | $$O(n)$$ |
| `monge_shortest_path_exact<T = long long>(n,k,w)` | ちょうど $$k$$ 辺の最小コストと頂点列を `std::pair<T, std::vector<int>>` で返します。 | $$O(n\log(B+2))$$ |
| `monge_shortest_path_at_most<T = long long>(n,k,w)` | 高々 $$k$$ 辺の最小コストと頂点列を同じ型で返します。 | $$O(n\log(B+2))$$ |
| `LARSCH(n,cost,comp = std::less<>{})` | 遷移先を頂点 1 から順に処理するオブジェクトを作ります。 | $$O(n)$$ |
| `solver.get_argmin()` | 次の頂点への最適な遷移元を `int` で返します。同値なら最小の頂点番号を選びます。 | 合計 $$O(n)$$ |

## Monge 最短路

`n` は非負の `int` です。`w(l,r)` は $0\le l<r<n$ の全ての組で定義し、任意の $0\le a<b<c<d<n$ について次を満たすようにします。

$$
w(a,c)+w(b,d)\le w(a,d)+w(b,c)
$$

3 関数とも `w(from, to)` は辺のコストだけを返します。負の辺も使えます。通常版では辺のコストと距離の和が型 `T` に収まり、コストを計算する途中でもオーバーフローしないようにしてください。距離の型を広げるには `monge_shortest_path<__int128_t>(n,w)` のように指定します。

`dp` と `pre` の長さはどちらも $n$ です。$n=0$ では両方とも空です。$n\ge 1$ では `dp[0] = 0`、`pre[0] = -1` です。各 $r>0$ について

$$
dp[r]=\min_{0\le l<r}\bigl(dp[l]+w(l,r)\bigr)
$$

を満たし、`pre[r]` は最小値を達成する最小の $l$ です。終点から `pre` を 0 までたどり、順序を反転すると経路を復元できます。辺数には制限がありません。

## 辺数制限付き Monge 最短路

長さ $N$ の配列を分割するときは、辺 $l\to r$ を区間 $[l,r)$ に対応させます。境界は $0,\ldots,N$ なので、頂点数は $N+1$ です。

- ちょうど $K$ 区間に分けるときは、累積和 `s` を使って `monge_shortest_path_exact(s.size(), K, w)` とします。
- 座標列 `x` の始点から終点までに高々 $K$ 回立ち寄れるときは、`monge_shortest_path_at_most(x.size(), K + 1, w)` とします。中継点に費用がかかる場合は、終点では費用を加えません。

### 引数と経路

- `n` と `k` は `int` で、$n\ge 0$ とします。`w(l,r)` は $0\le l<r<n$ で定義し、同じ引数には常に同じ整数を返してください。負のコストも使えます。
- `path` は始点 0 と終点 $n-1$ を含む狭義単調増加の頂点列です。使用辺数は `path.size()-1` です。最適経路が複数あればそのうち 1 本を返します。
- 解がない場合は `{std::numeric_limits<T>::max(), {}}` を返します。コストが型の最大値になる場合と区別するため、`path.empty()` で判定してください。
- $n\ge 2$ では、ちょうど $k$ 辺なら $1\le k<n$、高々 $k$ 辺なら $k\ge 1$ で解があります。$n=1$ では 0 辺の経路 `{0}` だけがあり、コストは 0 です。$n=0$ や $k<0$ では解がありません。
- `T` は最終コストを格納できる符号付き整数型です。64 bit を超える答えには `monge_shortest_path_exact<__int128_t>(n,k,w)` のように指定します。内部の差分とペナルティ付き距離は `__int128_t` で計算します。辺コストが 64 bit 整数なら内部の演算はこの範囲に収まります。それより大きい値を使う場合は、中間値も含めてこの型に収めてください。`w` 自体の計算でもオーバーフローに注意してください。

Monge 性は実行時に検査しません。辺は全て存在する前提です。無効な辺に大きい値を置く場合も、上の不等式を含めて条件を確認してください。

### ペナルティと経路復元

ちょうど $t$ 辺の最小コストを $f(t)$ とすると、Monge 性から $f$ は下に凸です。各辺に整数 $x$ を加えた Monge 最短路を解くと、$f(t)+xt$ が最小となる経路を得ます。最適な直前の頂点を左優先で選ぶと、その頂点番号が単調に増えるため、始点からの辺数も広義単調増加になります。従って同値の経路のうち最少辺数を選べます。

ペナルティを上げると最適な辺数は広義単調減少します。$n\ge 3$ での探索範囲は $f(1)-f(2)$ と $f(n-2)-f(n-1)$ から決めます。前者は 1 区間を 2 つに分ける位置を、後者は隣り合う 2 区間をまとめる位置を全探索して求められます。64 bit 以内の辺コストで $k=2$ なら中継点を直接列挙します。高々 $k$ 辺のペナルティ探索ではまず $x=0$ を試し、上限を超えるときだけ正の範囲を探します。

探索では、最適辺数が $k$ を超える側と下回る側の経路を保持します。辺のコストが 64 bit 以内なら、両経路のペナルティ付きコストが一致する点や、辺数を線形補間して得た点を先に試します。試行回数に上限を設け、その後は二分探索するため、最悪計算量は変わりません。

最適辺数が $k$ を飛び越えたときも経路を復元します。整数 $x$ で最少辺数の最適解が $t>k$ 辺なら、$f(t-1)-f(t)\ge x+1$ です。凸性から $x+1$ でもその $t$ 辺の経路は最適です。そこで $x+1$ で同じコストを取る長短 2 本の経路を、Monge 不等式でコストが増えない位置でつなぎ替え、ちょうど $k$ 辺にします。

## LARSCH で頂点ごとに値を確定する

`LARSCH` を直接使う場合は、`cost(from, to)` に `dp[from]` を含めます。`get_argmin()` が返すのは `from` です。次の呼び出しまでに `dp[to]` を確定してください。

```cpp
#include "MongeShortestPath.hpp"
#include <cassert>

int main() {
    int n = 7;
    std::vector<long long> dp(n);
    std::vector<int> pre(n, -1);
    auto cost = [&](int from, int to) {
        long long d = to - from;
        return dp[from] + d * d + 9;
    };
    LARSCH solver(n, cost);
    for (int to = 1; to < n; ++to) {
        int from = solver.get_argmin();
        pre[to] = from;
        dp[to] = cost(from, to);
    }
    assert(dp[5] == 31 && pre[5] == 2);
    assert(dp[6] == 36 && pre[6] == 3 && pre[3] == 0);
}
```

1 回目は頂点 1 への遷移元 0 を返します。$k$ 回目は頂点 $k$ に対する最適な遷移元を $0,\ldots,k-1$ から選びます。内部での `cost(from, to)` の呼び出しは `0 <= from < k <= to < n` を満たします。**遷移先は先読みしますが、遷移元は確定済みの頂点に限ります。** 一度使えるようになった遷移元の値は以後変更しないでください。

- `get_argmin()` は最大 $n-1$ 回呼べます。`n <= 1` の場合は呼べません。初めから計算し直すときはオブジェクトを作り直します。
- `comp(x,y)` は $x$ を $y$ より優先するときに真となる狭義弱順序です。最大化には `std::greater<>{}` を渡します。比較で同値なら遷移元の頂点番号が小さい方を採用します。
- `cost` と `comp` は値で保持します。参照キャプチャした変数は最後の呼び出しまで有効にしてください。

### 完全単調性の条件

最小化では、任意の $0\le a<b<c<d<n$ について次が必要です。

$$
\mathrm{cost}(a,c)>\mathrm{cost}(b,c)
\implies
\mathrm{cost}(a,d)>\mathrm{cost}(b,d)
$$

つまり、頂点 $c$ への遷移で $b$ の方が $a$ より安ければ、それ以降の頂点でも $b$ の方が安くなります。最大化では不等号が逆になります。完全単調性や Monge 性は実行時に検査しません。

最短路では `cost(from, to) = dp[from] + w(from, to)` です。Monge 不等式では遷移元ごとの定数が相殺されるため、上の条件が成立します。

### 行列で使う場合

0 始まりの $h$ 行の下三角行列 `A[row][col]` を扱う場合は `LARSCH solver(h + 1, cost);` とし、`cost(from, to)` で `A[to - 1][from]` を返します。最適列の単調性だけでは使えません。遷移元の値が全て確定済みの長方形行列には [Monotone Minima・SMAWK](MonotoneMinima.md) も使えます。

## 計算量と依存関係

各再帰段で 1 行おきに暫定解を求め、残りの行では前後の最適列の間を走査します。子に渡す列をスタックで絞り、各段の行数が半減するため、全体で時間・空間ともに $O(n)$ です。1 回の問い合わせの時間は一定とは限りません。

辺数制限付きでは、各区間の分割によるコスト差の絶対値は $3B$ 以下です。1 回の最短路計算は $O(n)$、探索全体は $O(n\log(B+2))$ 時間、補助空間は $O(n)$ です。GCC・Clang の C++17 以降で `__int128_t` が使える環境を想定しています。標準ライブラリのみを使います。`LARSCH.hpp` と `MongeEdgeCount.hpp` からも同じ機能を利用できます。
