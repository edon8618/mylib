---
title: Functional Graph のジャンプと経路集約
documentation_of: //FunctionalGraph.hpp
library_category: graph/functional_graph
---

全頂点の出次数が 1 のグラフで、指定回数後の頂点や遷移中に通る辺の重みを集約します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "FunctionalGraph.hpp"
int main(){
    vector<long long> to = {1,2,3,2,0};
    FunctionalGraph fg(to);  // vector<long long> でもよい
    vector<int> to2 = {1,2,3,2,0};
    fg.build(to2);           // vector<int> でもよい
    assert(fg.jump(4,3) == 2);
    assert(fg.jump(4,1000000000000000000ULL) == 3);
    assert(fg.distance_to_cycle(4) == 3);
    assert(fg.entry_vertex(4) == 2 && fg.cycle_length(4) == 2);

    vector<long long> w = {1,3,5,7,11};
    FunctionalGraphSum<long long> fs(fg,w);
    vector<int> wi = {1,3,5,7,11};
    FunctionalGraphSum<long long> fs2(fg,wi); // int -> long long も可
    assert(fs2.sum(4,3) == 15);
    auto [v,s] = fs.jump_fold(4,3);
    assert(v == 2 && s == 15);

    FunctionalGraphMax<long long> fm(fg,w);
    FunctionalGraphMin<long long> fn(fg,w);
    assert(fm.max(4,3) == 11 && fn.min(4,3) == 1);

    struct M {
        using S = string;
        static S op(const S& a,const S& b){ return a+b; }
        static S e(){ return ""; }
    };
    vector<string> letters = {"a","b","c","d","e"};
    FunctionalGraphMonoid<M> fmon(fg,letters);
    assert(fmon.fold(4,4) == "eabc");
    cout << fg.jump(4,3) << '\n'; // 2
}
```

頂点数を $n$、サイクル外の最大距離を $D$、$L=\max(1,\lceil\log_2(D+1)\rceil)$、$b=\lceil n/64\rceil$ とし、型の演算とコピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `FunctionalGraph()` | 空で構築 | $$O(1)$$ |
| `FunctionalGraph(to)`, `build(to)` | 整数配列の遷移先で構築または再構築 | $$O(nL)$$ |
| `jump(v,t)` | `t` 回遷移した頂点を `int` で返す | $$O(1)$$ |
| `ancestor(v,steps)` | サイクル到達までの範囲で `steps` 回後の頂点を返す | $$O(1)$$ |
| `distance_to_cycle(v)`, `entry_vertex(v)`, `cycle_length(v)` | サイクルまでの距離、入口、周期を `int` で返す | $$O(1)$$ |
| `on_cycle(v)`, `cycles()` | サイクル上かを `bool`、サイクル数を `int` で返す | $$O(1)$$ |
| `FunctionalGraphSum<T>()`, `FunctionalGraphMonoid<M>()` | 未構築の集約を作る | $$O(1)$$ |
| `FunctionalGraphSum<T>(fg,w)`, 和の `build(fg,w)` | 和を前計算 | $$O(n)$$ |
| `FunctionalGraphMax<T>(fg,w,id=lowest())`, `FunctionalGraphMin<T>(fg,w,id=max())`, 両者の `build(fg,w,id)` | 最大・最小を前計算 | $$O(nL+b\log b)$$ |
| `FunctionalGraphMonoid<M>(fg,w)`, モノイドの `build(fg,w)` | 非可換でもよい集約を前計算 | $$O(nL)$$ |
| `sum(v,t)`, `max(v,t)`, `min(v,t)`, `extreme(v,t)`, 和・最大・最小の `fold(v,t)` | 選んだ集約を `T` で返す | $$O(1)$$ |
| 各重み付き型の `jump(v,t)` | 到着頂点を返す | $$O(1)$$ |
| 和・最大・最小の `jump_fold(v,t)` | 到着頂点と集約を `pair<int,T>` で返す | $$O(1)$$ |
| 一般モノイドの `fold(v,t)`, `jump_fold(v,t)` | 集約 `M::S`、または到着頂点との組 | $$O(L+\log n+\log(t+1))$$ |

頂点は 0 始まりで、遷移先と頂点数は `int` に収めます。非空の本体を構築し、各 `to[v]` を有効な番号にします。`ancestor` は `0 <= steps <= distance_to_cycle(v)` を満たします。重み列は頂点数と同じ長さで、別の型から暗黙変換できる要素も使用できます。

重み `w[v]` は `v` を出るときに消費します。`t` は `unsigned long long` で、集約対象は出発頂点から順に `t` 個です。到着頂点の重みは含みません。`t=0` では和は `T{}`、最大・最小は `id`（既定は `numeric_limits<T>::lowest()/max()`）、一般モノイドは `M::e()` です。最大・最小の `id` は各重みに対する極値演算の単位元となる値を指定します。和は加減算と周回数との積が必要で、中間値も型に収めます。一般モノイドは `M::op` の結合律と両側単位元を満たします。任意で `M::repeat(x,k)` を定義でき、定数時間なら周回集約の対数項を省けます。

集約は本体を参照します。生存中の集約が参照する本体を破棄・移動・再構築しないでください。公開配列と `FunctionalGraphRMQ` は内部用です。

## 計算量・依存関係

本体の保持領域は $O(nL)$、追加の集約は和が $O(n)$、極値が $O(nL+b\log b)$、一般モノイドが $O(nL)$ です。GNU C++20 以降を使用します。

標準ライブラリを使用します。
