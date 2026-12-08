---
title: 燃やす埋める・順序付き多値最適化
documentation_of: //ProjectSelection.hpp
library_category: flow/optimization
---

2 値の劣モジュラコストや順序付き多値の Monge コストを最小カットで最小化します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include <atcoder/maxflow>
using namespace atcoder;
using ll = long long;
#include "ProjectSelection.hpp"
int main(){
    ProjectSelection<ll> psp(2);
    psp.add_node(0,0,3); psp.add_node(1,4,0);
    psp.add_penalty_01(0,1,2);
    assert(psp.solve() == 2);
    assert((psp.get_assignment() == vector<int>{0,1}));
    ProjectSelectionMulti<ll> multi({3});
    multi.add_unary_cost(0,vector<long long>{5,1,4});
    assert(multi.solve() == 1 && multi.get_assignment()[0] == 1);
    cout << psp.get_assignment()[1] << '\n'; // 1
}
```

構築されるネットワークの頂点・辺数を $V,E$、変数 $u$ の値の候補数を $K_u$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `ProjectSelection()`, `ProjectSelection<Cap>(n)` | 既定構築、または `n` 変数で初期化 | 順に $$O(1)$$、$$O(V)$$ |
| `add_node(v,c0,c1)` | 各値の単項コストを加算 | 償却 $$O(1)$$ |
| `add_penalty_01(u,v,w)`, `add_penalty_10(u,v,w)` | 指定組合せの非負の罰則を加算 | 償却 $$O(1)$$ |
| `add_pair(u,v,c00,c01,c10,c11)` | 劣モジュラなペアコストを加算 | 償却 $$O(1)$$ |
| `ProjectSelectionMulti<Cap>(K,inf_cap=1e15)` | 各変数 `i` の値域を `0..K[i]-1` として構築 | $$O(V)$$ |
| `add_unary_cost(u,C)` | 候補順の単項コストを加算 | 償却 $$O(K_u)$$ |
| `add_binary_cost(u,v,M)` | Monge 行列のペアコストを加算 | 償却 $$O(K_uK_v)$$ |
| `solve()`（両型） | 最小コストを `Cap` で返す | $$O(V^2E)$$ |
| `get_assignment()`（両型） | 最小カットに対応する割当てを `vector<int>` で返す | $$O(V+E)$$ |

`Cap` は符号付き整数です。2 値版は頂点数を指定して初期化し、0 が始点側、1 が終点側です。ペアコストは `c00+c11 <= c01+c10` を満たします。多値版は `K[i] >= 1` で、隣接する 2 行 2 列の主対角和が副対角和以下になる行列を渡します。`inf_cap` は有限コストの差を十分上回らせ、容量・累積コストを `Cap` に収めます。全登録後に一度 `solve` して割当てを取得します。再度の `solve` は残余流を継続します。

## 計算量・依存関係

保持・作業領域は $O(V+E)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 AtCoder Library（ACL）を使用します。 事前定義が必要な名前は `ll` です。 使用例は GNU C++17 で実行できます。
