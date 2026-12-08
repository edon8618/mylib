---
title: 符号付き下限・需給付き最大流
documentation_of: //mf_graph_lb.hpp
library_category: flow/max_flow
---

有向辺の下限・上限と各頂点の供給量を満たすフローを復元し、始点・終点間の最大または最小流量を求めます。

```cpp
#include "mf_graph_lb.hpp"
#include <cassert>
int main(){
    mf_graph_lb<long long> g(2);
    g.add_edge(0,1,2,5);
    assert(!g.feasible());       // 需給0の循環流は不可能
    assert(g.flow(0,1,3)==3);   // 最終流量の上限3
    assert(g.min_flow(0,1)==2);
    assert(!g.flow(0,1,1));     // 下限2と矛盾
}
```

頂点数を $V$、辺数を $E$ とし、補助グラフ上の最大流の時間を $T=O((V+2)^2(E+V+2))$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `mf_graph_lb<Cap>(n)` | 空グラフを作る | $$O(V)$$ |
| `add_edge(from,to,cap)`, `add_edge(from,to,lower,upper)` | 下限 0 または指定下限の辺を追加し番号を返す | 償却 $$O(1)$$ |
| `add_supply(v,b)` | 頂点 `v` の供給量に `b` を加算 | $$O(1)$$ |
| `feasible()` | 全頂点の収支が指定通りになるフローを探し、成否を `bool` で返す | $$T$$ |
| `flow(s,t)`, `flow(s,t,limit)` | 実行可能な最終流量の最大値を `optional<Cap>` で返す。第 3 引数は最終流量の上限 | $$T$$ |
| `min_flow(s,t)` | 実行可能な最終流量の最小値を `optional<Cap>` で返す | $$T$$ |
| `has_solution()`, `get_edge(i)` | 最後の解が有効かの判定、`edge{from,to,cap,flow,lower}` の取得。`cap` は上限 | $$O(1)$$ |
| `edges()` | 全辺を追加順に `vector<edge>` で返す | $$O(E)$$ |

`Cap` は符号付き整数、頂点・辺番号は 0 始まりです。供給量 $b_v$ は流出量−流入量で初期値は 0、全頂点での和は 0 が必要です。始点・終点付きでは収支を $b_s+F,b_t-F$ として符号付きの $F$ を求めます。厳密に $F$ を固定するには供給量に $F,-F$ を加えて `feasible()` を使います。`s != t`、`lower <= upper` とし、差や補助流量・需給量を `Cap` に収めます。

求解するたび元の制約から計算します。いずれの `flow` 系も解がなければ `nullopt` です。失敗時は流量が下限に戻り、制約追加でも解の有効性が失われます。流量を読むときは `has_solution()` を確認します。

## 計算量・依存関係

保持・作業領域は $O(V+E)$ です。GNU C++17 以降、`__int128`、`mf_graph.hpp` を使用します。

標準ライブラリを使用します。
