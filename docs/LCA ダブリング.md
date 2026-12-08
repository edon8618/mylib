---
title: LCA（ダブリング）
documentation_of: //LCA ダブリング.hpp
library_category: tree/query
---

根付き木で最近共通祖先、経路の辺数、指定段数上の祖先を求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "LCA ダブリング.hpp"
int main(){
    vector<vector<long long>> g = {{1},{0,2},{1}};
    LCA lca(g);
    assert(lca.query(1,2) == 1 && lca.dist(0,2) == 2);
    assert(lca.kth_ancestor(2,2) == 0);
    cout << lca.dist(0,2) << '\n';
}
```

頂点数を $n$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `LCA(const vector<vector<ll>>& g,root=0)` | 指定根で前計算 | $$O(n\log n)$$ |
| `query(u,v)`, `dist(u,v)` | 最近共通祖先・経路の辺数を `int` で返す | $$O(\log n)$$ |
| `kth_ancestor(v,k)` | `k` 段上の頂点を `int` で返す。負または深さ超過は `-1` | $$O(\log n)$$ |
| `is_ancestor(p,s)` | `p` が `s` の祖先かを `bool` で返す。同じ頂点なら真 | $$O(\log n)$$ |

0 始まりの非空な無向木を渡します。`k=0` は頂点 `v` 自身です。[Euler tour 版](LCA%20eulor%20tour%20%2B%20sparse%20table.md) と同じグローバル型名を使うため、翻訳単位では一方を選びます。

## 計算量・依存関係

保持領域は $O(n\log n)$ で、DFS は最悪 $O(n)$ の再帰深さです。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 事前定義が必要な名前は `ll` です。 使用例は GNU C++17 で実行できます。
