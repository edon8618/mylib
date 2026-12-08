---
title: 最大流
documentation_of: //mf_graph.hpp
library_category: flow/max_flow
---

Dinic 法で有向グラフの最大流を求めます。残余グラフを保持するため、続けて増流できます。

```cpp
#include "mf_graph.hpp"
#include <cassert>
int main(){
    flow_core::mf_graph<long long> g(3);
    g.add_edge(0,1,5); g.add_edge(1,2,4);
    assert(g.flow(0,2,2)==2);
    assert(g.flow(0,2)==2);
    assert(g.get_edge(0).flow==4);
}
```

頂点数を $V$、登録辺数を $E$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `flow_core::mf_graph<Cap>(n)` | 頂点数 `n` の空グラフを作る | $$O(V)$$ |
| `add_edge(from,to,cap)` | 有向辺を追加し辺番号を `int` で返す | 償却 $$O(1)$$ |
| `add_residual_edge(from,to,forward,backward)` | 容量 `forward+backward`、流量 `backward` の辺を追加し番号を返す | 償却 $$O(1)$$ |
| `flow(s,t)`, `flow(s,t,limit)` | 限度内で追加できた最大流量を `Cap` で返す | $$O(V^2E)$$ |
| `get_edge(i)`, `change_edge(i,new_cap,new_flow)` | `edge{from,to,cap,flow}` の取得、または容量と流量の変更 | $$O(1)$$ |
| `edges()` | 全辺を追加順に `vector<edge>` で返す | $$O(E)$$ |
| `min_cut(s)` | 残余グラフの到達可能性を `vector<bool>` で返す | $$O(V+E)$$ |

`Cap` は符号付き整数です。頂点・辺番号は 0 始まりで、多重辺・自己ループ・容量 0 の辺も番号を持ちます。`s != t`、容量・上限は非負、`0 <= new_flow <= new_cap` とします。上限の省略時は `numeric_limits<Cap>::max()` です。`change_edge` の後のフロー保存則は利用者が管理します。`min_cut` は最大まで流した時点で最小カットを与えます。

## 計算量・依存関係

保持領域は $O(V+E)$ です。GNU C++17 以降と `__int128` を使用します。不正な引数や検査対象の範囲超過は例外になります。

標準ライブラリを使用します。
