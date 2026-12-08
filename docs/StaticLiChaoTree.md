---
title: 座標登録型 Li Chao 木
documentation_of: //StaticLiChaoTree.hpp
library_category: data_structure/line_query
---

事前登録した座標で、追加した直線・線分の最大値を求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "StaticLiChaoTree.hpp"

int main() {
    StaticLiChaoTree<long long> tree({0, 1, 2}, -1000);
    tree.add_line(1, 0);
    tree.add_segment(0, 8, 1, 2);
    assert(tree.query(1) == 8);
    assert(tree.query(2) == 2);
}
```

登録座標数を $n$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `StaticLiChaoTree<T>(xs,inf_val)` | 座標をソート・統合し空の木を構築 | $$O(n\log n)$$ |
| `add_line(m,c)` | 全登録座標に $$y=mx+c$$ を追加 | $$O(\log n)$$ |
| `add_segment(m,c,l,r)` | 半開区間 $$[l,r)$$ に直線を追加 | $$O(\log^2 n)$$ |
| `query(x)` | 最大値を `T` で返す。未登録または線がなければ `inf_val` | $$O(\log n)$$ |

座標・傾き・切片は `T` です。`inf_val` を取り得る評価値以下にし、評価値や検索時の座標差も `T` の範囲に収めます。`l >= r` の線分追加は無操作です。浮動小数点版は座標の統合・検索・区間境界に $10^{-9}$ の許容誤差を使います。空の座標列は `{0}` に置き換えられます。最小値には傾き・切片・結果の符号反転を使えます。

## 計算量・依存関係

保持領域は $O(n)$ です。座標配列・木は内部状態です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
