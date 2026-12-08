---
title: 削除可能優先度キュー
documentation_of: //ErasablePriorityQueue.hpp
library_category: data_structure/priority_queue
---

優先度順の取得に加えて、指定値を 1 個ずつ削除予約できます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "ErasablePriorityQueue.hpp"
int main(){
    ErasablePriorityQueue<long long> pq;
    pq.push(3); pq.push(7); pq.push(7); pq.erase(7);
    assert(pq.top() == 7 && pq.size() == 2);
    pq.pop();
    cout << pq.top() << '\n'; // 3
}
```

内部に蓄積した要素数を $p$ とし、比較・コピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `ErasablePriorityQueue()` | 空で構築 | $$O(1)$$ |
| `push(val)`, `erase(val)` | 追加・削除予約 | 償却 $$O(\log p)$$ |
| `top()`, `empty()`, `pop()` | 先頭値 `T`、空判定 `bool`、先頭 1 個の削除 | 償却 $$O(\log p)$$、最悪 $$O(p\log p)$$ |
| `size()` | 有効要素数を `size_t` で返す | $$O(1)$$ |

`ErasablePriorityQueue<T,Compare=std::less<T>>` の既定は最大値優先です。最小値優先は `std::greater<T>` を使います。比較器で等価な値と `==` が整合する型を使います。`erase` には存在する有効要素を渡します。空で `top()` は呼ばず、空での `pop()` は無操作です。

## 計算量・依存関係

保持領域は $O(p)$ です。予約した値は先頭になった際に取り除きます。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
