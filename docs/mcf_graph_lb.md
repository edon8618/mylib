---
title: 符号付き下限・需給付き最小費用流
documentation_of: //mcf_graph_lb.hpp
library_category: flow/min_cost_flow
---

辺の下限・上限と頂点の需給を満たし、総費用を最小にするフローを復元します。負費用の循環も利用します。

```cpp
#include "mcf_graph_lb.hpp"
#include <cassert>
int main(){
    mcf_graph_lb<long long,long long> g(3);
    g.add_edge(0,1,1,3,-2); g.add_edge(1,2,1,3,5); g.add_edge(0,2,2,6);
    auto r=g.flow(0,2,4);
    assert(r && r->first==4 && r->second==15);
    assert(g.flow_exact(0,2,2)==6);
    assert(!g.flow_exact(0,2,0));
    g.add_supply(0,2); g.add_supply(2,-2);
    assert(g.flow()==6); // 頂点0が2供給、頂点2が2需要
}
```

頂点数を $V$、辺数を $E$ とし、下限付き最大流の時間を $T_f$、費用最適化を $T_c$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `mcf_graph_lb<Cap,Cost>(n)` | 空グラフを作る | $$O(V)$$ |
| `add_edge(from,to,cap,cost)`, `add_edge(from,to,lower,upper,cost)` | 下限 0 または指定下限の辺を追加し番号を返す | 償却 $$O(1)$$ |
| `add_supply(v,b)` | 頂点の供給量に加算 | $$O(1)$$ |
| `flow()` | 指定需給を満たす最小総費用を `optional<Cost>` で返す | $$O(T_f+T_c)$$ |
| `flow(s,t)`, `flow(s,t,limit)` | 最終流量を最大化し、その流量での最小総費用とともに `optional<pair<Cap,Cost>>` で返す | $$O(T_f+T_c)$$ |
| `flow_exact(s,t,target)` | 最終流量を固定した最小総費用を `optional<Cost>` で返す | $$O(T_f+T_c)$$ |
| `has_solution()`, `get_edge(i)` | 最後の解が有効かの判定、`edge{from,to,cap,flow,cost,lower}` の取得。`cap` は上限 | $$O(1)$$ |
| `edges()` | 全辺を追加順に `vector<edge>` で返す | $$O(E)$$ |

型はともに符号付き整数で、番号は 0 始まりです。供給量は初期値 0 の流出超過量で、総和は 0 とします。始点・終点では元の収支にそれぞれ $F,-F$ を加えます。最終流量 $F$ は負でもよく、`limit` はその上限です。全求解操作で実行不可能なら `nullopt` です。求解は毎回元の制約から始まり、失敗時の流量は下限です。制約変更後は再求解します。

`s != t`、`lower <= upper` とし、容量差・流量・補助需給を `Cap` に、総費用を `Cost` に、中間積やポテンシャルを 128 bit に収めます。例外時の状態復元は保証されません。

## 計算量・依存関係

保持・作業領域は $O(V+E)$ です。$T_f=O((V+2)^2(E+V+2))$ で、$T_c$ の目安と未確認範囲は [負閉路対応の最小費用流](mcf_graph.md) を参照してください。GNU C++17 以降、`__int128`、`mf_graph_lb.hpp`、`mcf_graph.hpp` を使用します。

標準ライブラリを使用します。
