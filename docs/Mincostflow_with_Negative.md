---
title: 負コスト辺付き最小費用流とスロープ
documentation_of: //Mincostflow_with_Negative.hpp
library_category: flow/min_cost_flow
---

負コスト辺を含むネットワークで最小費用流と費用関数の折れ点を求めます。負閉路のない入力を想定します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include <atcoder/mincostflow>
using namespace atcoder;
#include "Mincostflow_with_Negative.hpp"
int main(){
    MinCostFlowWithNegative<long long,long long> g(3);
    g.add_edge(0,1,2,-3); g.add_edge(1,2,2,5);
    auto [f,cost] = g.flow(0,2,2);
    assert(f == 2 && cost == 4 && g.get_edge(0).flow == 2);
    cout << f << ' ' << cost << '\n';
}
```

頂点数を $V$、辺数を $E$、流量上限を $F$、折れ点数を $B$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `MinCostFlowWithNegative<Cap,Cost>(n)` | 空グラフを作る | $$O(V)$$ |
| `add_edge(from,to,cap,cost)` | 有向辺を登録。容量 0 は登録を省略 | 償却 $$O(1)$$ |
| `flow(s,t,flow_limit=numeric_limits<Cap>::max())` | 流せた量と最小費用を `pair<Cap,Cost>` で返す | 後述 |
| `slope(s,t,flow_limit=numeric_limits<Cap>::max())` | 費用関数の折れ点を `vector<pair<Cap,Cost>>` で返す | 後述 |
| `get_cost(slope_data,f)` | 折れ線を補間して費用を `Cost` で返す。空の折れ点列・最大流量超過は `INF_COST`、非空列で `f <= 0` は 0 | $$O(\log B)$$ |
| `get_edge(i)`, `edges()` | `Edge{from,to,cap,flow,cost}` を 1 辺または全辺分返す | 順に $$O(1)$$、$$O(E)$$ |

`Cap` は整数、`Cost` は符号付き整数を使います。頂点・登録済みの辺番号は 0 始まりで、`s != t`、容量・流量上限は非負です。到達不可は `{0,0}` または `{{0,0}}`、負閉路検出時は 0 費用の代わりに `-INF_COST` が入ります。この特殊な折れ点列を `get_cost` に渡さないでください。`INF_COST` は `numeric_limits<Cost>::max()/2` です。各求解は元容量からやり直し、早期終了時は以前の辺流量が残ることがあります。費用差や流量との積は型に収め、到達可能な最短距離を `INF_COST` 未満に収めます。

## 計算量・依存関係

保持・作業領域は $O(V+E)$ です。求解は SPFA（通常の目安 $O(VE)$）と ACL の増加路処理（整数容量で $O(F(V+E)\log V)$）を使います。この負閉路判定と実装固有の最悪時間は未確認です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 AtCoder Library（ACL）を使用します。 使用例は GNU C++17 で実行できます。
