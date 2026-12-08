---
title: 座標登録型 2 次元セグメント木
documentation_of: //Static2Dsegtree.hpp
library_category: data_structure/range_query
---

登録した点の値を更新し、半開長方形内の値をオンラインで集約します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "Static2Dsegtree.hpp"
long long op(long long a,long long b){ return a+b; }
long long e(){ return 0; }
int main(){
    Static2DSegTree<long long,op,e> seg({{1,2},{3,4}});
    seg.add(1,2,5); seg.set(3,4,7);
    assert(seg.prod(0,4,0,5) == 12);
    cout << seg.prod(0,3,0,5) << '\n'; // 5
}
```

登録点数を $n$ とし、座標の比較とモノイド演算は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `Static2DSegTree<S,op,e,Coord=long long>(pts)` | 座標対の列から構築し、各点を `e()` で初期化 | $$O(n\log n)$$ |
| `set(x,y,val)` | 点の値を上書き | $$O(\log^2 n)$$ |
| `add(x,y,val)` | 点の値を `op(現在値,val)` に更新 | $$O(\log^2 n)$$ |
| `get(x,y)` | 点の値を `S` で返す。未登録は `e()` | $$O(\log n)$$ |
| `prod(min_x,max_x,min_y,max_y)` | $$[min_x,max_x)\times[min_y,max_y)$$ の集約を `S` で返す | $$O(\log^2 n)$$ |

`op` は結合的・可換とし、`e()` は両側単位元です。`set/add` には登録済み座標を渡します。重複座標は統合します。問い合わせ境界は未登録でも指定できます。

## 計算量・依存関係

保持領域は $O(n\log n)$ です。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
