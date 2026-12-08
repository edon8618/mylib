---
title: 負閉路対応の最小費用流
documentation_of: //mcf_graph.hpp
library_category: flow/min_cost_flow
---

追加流量を最大にした後、各頂点の収支を固定して総費用を最小化します。負費用閉路による循環流にも対応します。

```cpp
#include "mcf_graph.hpp"
#include <cassert>
int main(){
    flow_core::mcf_graph<long long,long long> g(4);
    g.add_edge(0,1,3,2); g.add_edge(2,3,1,-5); g.add_edge(3,2,1,1);
    // 0->1 に2流す費用4と、独立した負閉路の費用-4。
    auto [f,c]=g.flow(0,1,2);
    assert(f==2 && c==0 && g.cost()==0);
    auto [df,dc]=g.flow(0,1);
    assert(df==1 && dc==2 && g.cost()==2);
}
```

頂点数を $V$、辺数を $E$、辺費用の絶対値の最大を $C$、費用最適化の時間を $T_{\mathrm{cost}}$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `flow_core::mcf_graph<Cap,Cost>(n)` | 空グラフを作る | $$O(V)$$ |
| `add_edge(from,to,cap,cost)` | 辺を追加し番号を `int` で返す | 償却 $$O(1)$$ |
| `flow(s,t)`, `flow(s,t,limit)` | 追加流量と総費用の変化を `pair<Cap,Cost>` で返す | $$O(V^2E+T_{\mathrm{cost}})$$ |
| `minimize_circulation()` | 現在の頂点収支を固定して費用を最小化 | $$T_{\mathrm{cost}}$$ |
| `cost()`, `edges()` | 総費用 `Cost`・追加順の `vector<edge>` を取得 | $$O(E)$$ |
| `get_edge(i)`, `change_edge(i,new_cap,new_flow)` | `edge{from,to,cap,flow,cost}` を取得、または容量・流量を変更 | $$O(1)$$ |

`Cap,Cost` は符号付き整数です。番号は 0 始まりです。`s != t`、容量・上限は非負、`0 <= new_flow <= new_cap` とします。上限省略時は `numeric_limits<Cap>::max()` です。変更した流量の収支は呼び出し側で管理します。追加流量が 0 でも負閉路により費用が変わります。流量と費用・その差分を各型で、中間積とポテンシャルを 128 bit で表せる範囲で使います。例外時の状態復元は保証されません。

## 計算量・依存関係

保持・作業領域は $O(V+E)$ です。費用最適化は $O(\log(2+(V+1)C))$ 段の cost scaling を行います。標準的な評価 $O(V^2E\log(2+(V+1)C))$ が目安で、本実装固有の厳密な最悪上界は未確認です。GNU C++17 以降、`__int128`、`mf_graph.hpp` を使用します。

標準ライブラリを使用します。
