---
title: 長方形の和集合面積
documentation_of: //RectangleUnion.hpp
library_category: geometry/rectangle
---

軸平行長方形の和集合の面積を求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include <atcoder/lazysegtree>
using namespace atcoder;
using ll = long long;
#include "RectangleUnion.hpp"
int main(){
    vector<array<ll,4>> rects = {{0,2,0,2},{1,3,1,3}};
    assert(RectangleUnion::solve(rects) == 7);
    cout << RectangleUnion::solve(rects) << '\n';
}
```

長方形数を $n$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `RectangleUnion::solve(rects)` | `vector<array<long long,4>>` の和集合面積を `long long` で返す | $$O(n\log n)$$ |

各要素は `{x1,x2,y1,y2}` の順で、半開長方形 $[x_1,x_2)\times[y_1,y_2)$ を表します。`x1 < x2`、`y1 < y2` を満たします。空配列では 0 です。座標差、積、総面積を `long long` に収めます。公開 `Node` や作用関数は内部のセグメント木用です。

## 計算量・依存関係

作業領域は $O(n)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 AtCoder Library（ACL）を使用します。 事前定義が必要な名前は `ll` です。 使用例は GNU C++17 で実行できます。
