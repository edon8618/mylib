---
title: 重み付き木・直径・LCA・重心分解
documentation_of: //Tree.hpp
library_category: tree/query
---

静的な無向木の直径と経路を求め、LCA、経路距離、重心木を構築します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "Tree.hpp"
int main(){
    Tree<long long> tree(4);
    tree.add_edge(0,1,2); tree.add_edge(1,2,3); tree.add_edge(1,3,4);
    auto [diameter,path] = tree.get_diameter_and_path();
    tree.build_lca();
    assert(diameter == 7 && tree.get_lca(2,3) == 1);
    assert(tree.get_dist(2,3) == 7 && tree.get_xor_dist(2,3) == (3^4));
    tree.decompose();
    assert(tree.centroid_parent[1] == -1);
    cout << diameter << '\n';
}
```

頂点数を $n$ とし、辺重みの演算は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `Tree<T>(n)` | 空の隣接リストを作る | $$O(n)$$ |
| `add_edge(u,v,w)`, `add_edge(u,v)` | 重み `w` または 1 の無向辺を追加 | 償却 $$O(1)$$ |
| `get_diameter_and_path()` | 直径長と端点間の頂点列を `pair<T,vector<int>>` で返す | $$O(n)$$ |
| `build_lca(root=0)` | 指定の根で LCA・和距離・XOR 距離を前計算 | $$O(n\log n)$$ |
| `get_lca(u,v)` | 最近共通祖先を `int` で返す | $$O(1)$$ |
| `get_dist(u,v)`, `get_xor_dist(u,v)` | 経路重みの和・XOR を `T` で返す | $$O(1)$$ |
| `decompose()` | 重心木を構築し `centroid_parent` に親番号を格納 | $$O(n\log n)$$ |

頂点は 0 始まりです。`graph[v]` は `Edge{to,weight}` の隣接リストです。直径には非負の辺重みが必要で、空の木では `{0,{}}` を返します。LCA と重心分解には非空の木を使います。LCA 構築で XOR も求めるため、`T` は和・減算と XOR の使える型にします。全辺追加後に `build_lca` を一度呼びます。重心木の根の親は `-1` です。DFS や前計算用配列は内部用です。

## 計算量・依存関係

LCA の保持領域は $O(n\log n)$、その他は $O(n)$ です。DFS の再帰深さは最悪 $O(n)$ です。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
