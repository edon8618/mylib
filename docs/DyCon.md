---
title: オフライン動的連結性・巻き戻し Union-Find
documentation_of: //DyCon.hpp
library_category: graph/connectivity
---

時刻ごとの辺の追加・削除や値の寄与から、各時刻の成分を順番に処理します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "DyCon.hpp"
long long op(long long a,long long b){ return a+b; }
long long e(){ return 0; }
int main(){
    UnionFindUndo<long long,op,e> uf(3,vector<long long>{1,2,3});
    OfflineDynamicConnectivity<long long,op,e> dc(uf,3);
    dc.insert(0,0,1); dc.insert(1,1,2); dc.erase(2,0,1);
    dc.prod(1,2,10); dc.build();
    vector<long long> ans(3);
    dc.run([&](int t){ ans[t] = uf.comp_value(0); });
    assert((ans == vector<long long>{3,16,1}));
    for(long long x : ans) cout << x << '\n';
}
```

頂点数 $n$、時刻数 $Q$、記録した操作数 $m$、有効区間の総数 $I$ とし、値の演算・コピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `UnionFindUndo(n=0,init={})` | 値を指定して孤立頂点を作る。空の初期値列なら単位元 | $$O(n)$$ |
| `find(v)`, `comp_value(v)` | 根を `int`、成分集約を `S` で返す | $$O(\log n)$$ |
| `unite(u,v)` | 成分を併合し、併合したかを `bool` で返す | $$O(\log n)$$ |
| `prod_value(v,val)` | 成分集約へ `op(現在値,val)` を適用 | $$O(\log n)$$ |
| `snapshot()` | 履歴位置を `size_t` で返す | $$O(1)$$ |
| `rollback_to(checkpoint)` | 取得した履歴位置に巻き戻す | 巻き戻す記録数に比例 |
| `OfflineDynamicConnectivity(uf,Q)` | 外部の `UnionFindUndo` を参照して構築 | $$O(Q)$$ |
| `insert(idx,u,v)`, `erase(idx,u,v)` | 時刻 `idx` に辺を追加・削除 | 期待・償却 $$O(1)$$ |
| `prod_vertex_interval(a,b,v,val)`, `prod(a,v,val)` | 時刻 $$[a,b)$$ または $$[a,Q)$$ に頂点への寄与を記録 | 償却 $$O(\log Q)$$ |
| `build()` | 有効区間を確定してスケジュールを構築 | 期待 $$O(m+I\log Q)$$ |
| `run(f)` | 各時刻で `f(int idx)` を実行 | コールバックを除き $$O(Q+I\log Q\log n)$$ |

両型は `<S,op,e>` を取り、順序によらない成分集約には結合的・可換な `op` と両側単位元 `e()` を使います。`S` はコピー・既定構築可能とし、`init` は空か長さ `n` とします。時刻・頂点番号は 0 始まりです。辺は時刻順に登録し、最後の削除まで重複辺は有効です。未追加の辺の削除は前提違反です。

全操作を登録したら一度だけ `build()` し、コールバック内では `uf` を参照します。値の寄与は加算・合成として扱います。実行後、Union-Find は開始前に戻ります。`uf` は実行物より長く生存させます。`run` の再帰用引数と履歴・時間セグメント木は内部用です。

## 計算量・依存関係

領域は $O(n+Q+m+I\log Q)$ です。辺の管理にハッシュ表を使います。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
