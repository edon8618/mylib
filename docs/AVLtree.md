---
title: AVL 木の順序統計付き多重集合
documentation_of: //AVLtree.hpp
library_category: data_structure/associative
---

重複を許すキーの挿入・削除、順位、順位からの要素取得を行います。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "AVLtree.hpp"
int main(){
    AVLtree<long long> st;
    st.insert(5); st.insert(2); st.insert(5);
    assert(st.rank(5) == 1 && st.count(5) == 2);
    assert(st.at(1).value() == 5);
    st.erase(5);
    cout << st.size() << '\n'; // 2
}
```

現在の要素数を $n$、一括削除数を $k$ とし、キーの比較・コピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `AVLtree()`, `size()`, `empty()` | 空で構築。個数を `int`、空判定を `bool` で取得 | $$O(1)$$ |
| `clear()`, デストラクタ | 全要素を破棄 | $$O(n)$$ |
| `insert(key)` | 1 個追加し、追加前の `rank(key)` を `int` で返す | $$O(\log n)$$ |
| `erase(key)` | 先頭の同値要素を 1 個削除し順位を返す。不在時は `-1` | $$O(\log n)$$ |
| `erase_all(key)` | 同値の全要素を削除し個数を `int` で返す | $$O((k+1)\log n)$$ |
| `contains(key)`, `count(key)` | 存在判定を `bool`、出現数を `int` で返す | $$O(\log n)$$ |
| `at(i)` | 0 始まりの要素を `optional<T>` で返す。範囲外は `nullopt` | $$O(\log n)$$ |
| `rank(key)` | キーより前の要素数を `int` で返す | $$O(\log n)$$ |
| `lower_bound(key)`, `upper_bound(key)` | それぞれキー以上・超の最初の位置を `Iterator` で返す | $$O(\log n)$$ |
| `it.index()`, `it.valid()`, `++it`, `--it`, `it += k`, `it -= k`, `it + k`, `it - k` | 保持する順位、参照可能かの判定、順位の移動 | $$O(1)$$ |
| `*it` | 有効な順位の値を `T` で返す | $$O(\log n)$$ |
| `to_vector()` | 順序通りに `vector<T>` で列挙 | $$O(n)$$ |

`AVLtree<T,Comp=std::less<T>>` の順序は比較器 `Comp` に従います。`T` はコピー・代入可能とします。イテレータは順位を保持するため、更新で参照先が変わります。不在時の境界は `size()` の位置です。move 構築は定数時間です。move 代入は既存要素数に比例して破棄してから所有権を移します。ノードや根などの公開メンバは内部管理用です。

## 計算量・依存関係

保持領域は $O(n)$ です。構築した木のコピー操作は定義されていません。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
