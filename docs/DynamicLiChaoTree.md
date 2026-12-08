---
title: 動的 Li Chao 木
documentation_of: //DynamicLiChaoTree.hpp
library_category: data_structure/line_query
---

閉座標領域に直線・線分を追加し、指定座標での最大値を求めます。

```cpp
#include <bits/stdc++.h>
#include "DynamicLiChaoTree.hpp"

int main() {
    DynamicLiChaoTree<long long> tree(-10, 10, -1000);
    assert(tree.query(0) == -1000);
    tree.add_line(1, 0);
    tree.add_segment(0, 8, -2, 2);
    assert(tree.query(1) == 8);
    assert(tree.query(2) == 2);
}
```

座標の分割木の深さを $H$、確保済みノード数を $n$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `DynamicLiChaoTree<T>(lo,hi,identity)` | 空の閉領域を構築 | $$O(1)$$ |
| `add_line(m,c)` | 全域に $$y=mx+c$$ を追加 | 償却 $$O(H)$$ |
| `add_segment(m,c,l,r)` | 半開区間 $$[l,r)$$ に追加 | 償却 $$O(H^2)$$ |
| `query(x)` | 最大値を `T` で返す。該当する線がなければ `identity` | $$O(H)$$ |

`T` は 8 byte 以下の符号付き整数または浮動小数点型です。`lo > hi` や非有限の引数は `invalid_argument`、領域外への問い合わせは `out_of_range` を投げます。整数の評価は 128 bit で行い、答えが `T` に収まらなければ `overflow_error` を投げます。線分の `l >= r` は無操作です。領域外の部分は切り取られ、領域の右端を含む直線には `add_line` を使えます。浮動小数点では丸めや演算結果のオーバーフローを考慮します。

## 計算量・依存関係

整数領域の幅を $W$ とすると $H=O(\log W)$ です。浮動小数点では表現可能な値と分割に依存します。保持領域とコピーの時間は $O(n)$ です。

使用例の標準ヘッダーを対象ヘッダーの前に読み込みます。整数版は `__int128_t` を使用します。 使用例は GNU C++17 で実行できます。
