---
title: 重み付き Union-Find
documentation_of: //Weighted Union Find.hpp
library_category: data_structure/union_find
---

頂点間の相対値を制約として成分を併合し、同じ成分内で値の差を求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "Weighted Union Find.hpp"
int main(){
    WeightedUnionFind uf(3);
    uf.unite(0,1,4); uf.unite(1,2,-1);
    assert(uf.same(0,2) && uf.diff(0,2) == 3);
    cout << uf.diff(0,2) << '\n';
}
```

頂点数を $n$ とし、$\alpha$ は逆 Ackermann 関数です。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `WeightedUnionFind(n)` | `n` 個の独立な成分を作る | $$O(n)$$ |
| `find(x)`, `weight(x)` | 根・根から見た相対値を `long long` で返す | 償却 $$O(\alpha(n))$$ |
| `unite(x,y,w)` | `a[y]-a[x]=w` として併合。併合したとき `true` | 償却 $$O(\alpha(n))$$ |
| `same(x,y)` | 同じ成分かを `bool` で返す | 償却 $$O(\alpha(n))$$ |
| `diff(x,y)` | 同じ成分の `a[y]-a[x]` を `long long` で返す | 償却 $$O(\alpha(n))$$ |

頂点番号は 0 始まりで、引数は `long long` です。`unite` は既に同じ成分なら制約の整合性によらず `false` を返します。`diff` は `same` が真の場合に使います。重みと中間値を型に収めます。親・ランク・差分配列は内部管理用です。

## 計算量・依存関係

保持領域は $O(n)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 事前定義が必要な名前は `ll` です。 使用例は GNU C++17 で実行できます。
