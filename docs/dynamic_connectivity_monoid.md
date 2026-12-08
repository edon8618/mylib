---
title: オンライン動的連結性・成分集約
documentation_of: //dynamic_connectivity_monoid.hpp
library_category: graph/connectivity
---

単純無向グラフの辺追加・削除と頂点値の更新、連結成分の集約をオンラインで扱います。

```cpp
#include "dynamic_connectivity_monoid.hpp"
#include <cassert>

int add(int a, int b) { return a + b; }
int zero() { return 0; }

int main() {
    DynamicConnectivity<int, add, zero> graph(3, 12345);
    graph.set(0, 2);
    graph.set(1, 3);
    graph.add(0, 1);
    assert(graph.prod(0) == 5);
    graph.erase(0, 1);
    assert(!graph.same(0, 1) && graph.prod(0) == 2);
}
```

頂点数を $n$ とし、モノイド演算・コピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `DynamicConnectivityHDT(n,seed=entropy())` | 孤立頂点の値を単位元で初期化 | $$O(n)$$ |
| `add(u,v)`, `erase(u,v)` | 辺を追加・削除できたかを `bool` で返す | 厳密な最悪・償却上界は未確認 |
| `same(u,v)`, `size(v)`, `find(v)` | 連結判定 `bool`・成分サイズ `int`・成分トークン `uintptr_t` | Treap の高さについて期待 $$O(\log n)$$ |
| `set(v,x)`, `apply(v,x)` | 頂点値の上書き、`op(現在値,x)` による更新 | 期待 $$O(\log n)$$ |
| `get(v)` | 頂点値を `S` で返す | $$O(1)$$ |
| `prod(v)` | 成分全体の集約を `S` で返す | 期待 $$O(\log n)$$ |

`DynamicConnectivityHDT<S,op,identity>` と別名 `DynamicConnectivity<S,op,e>` を使えます。`S` は既定構築・コピー可能で、`op` は結合的かつ可換、`identity()` は両側単位元です。頂点番号は 0 始まりです。自己ループ、重複追加、不在辺の削除は `false` です。成分トークンは更新をまたいで保存しないでください。内部の木・辺管理構造は直接操作しません。

## 計算量・依存関係

領域は作成済みレベルと確保済みプールに依存し、削除済み辺の管理情報も残ります。標準設定では `DC_SCAN_BUDGET` は 32 です。`DC_SKIP_POOL_FREE=1` では破棄時のプール解放を省略します。GCC 向けの最適化 pragma を含みます。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
