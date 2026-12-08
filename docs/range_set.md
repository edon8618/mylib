---
title: 整数の区間集合
documentation_of: //range_set.hpp
library_category: data_structure/associative
---

重なる区間・隣接区間をまとめて、被覆判定、追加・削除、mex を扱います。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "range_set.hpp"
int main(){
    range_set<long long> rs;
    rs.insert(1,4); rs.insert(4,6);
    assert(rs.size() == 1 && rs.sum_all() == 5);
    rs.erase(2,3);
    assert(rs.mex(1) == 2);
    cout << rs.sum_all() << '\n'; // 4
}
```

現在の区間数を $n$、更新で触れる区間数を $k$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `range_set<T>()` | 空集合を作る | $$O(1)$$ |
| `covered(l,r)`, `covered(x)` | 区間全体が被覆済みかを `bool` で返す | $$O(\log n)$$ |
| `covered_by(l,r)`, `covered_by(x)` | 覆う区間を `pair<T,T>` で返す。なければ番兵 | $$O(\log n)$$ |
| `insert(l,r)`, `insert(x)` | 追加し、被覆の増加長を `T` で返す | $$O((k+1)\log n)$$ |
| `erase(l,r)`, `erase(x)` | 削除し、被覆の減少長を `T` で返す | $$O((k+1)\log n)$$ |
| `insert_ranges(l,r)`, `insert_ranges(x)` | 追加し、新たに覆われた部分を `vector<pair<T,T>>` で返す | $$O((k+1)\log n)$$ |
| `erase_ranges(l,r)`, `erase_ranges(x)` | 削除し、実際に取り除いた部分を `vector<pair<T,T>>` で返す | $$O((k+1)\log n)$$ |
| `mex(x=0)` | `x` 以上で最小の未被覆整数を `T` で返す | $$O(\log n)$$ |
| `sum_all()`, `size()` | 被覆総長を `T`、区間数を `int` で返す | $$O(1)$$ |
| `get()` | 区間集合のコピーを `set<pair<T,T>>` で返す | $$O(n\log n)$$ |
| `dump()` | 区間を標準出力に表示 | $$O(n)$$ |

`T` は符号付き整数です。区間は `l <= r` の半開区間で、1 点指定は $[x,x+1)$ を表します。全端点を $(-B,B)$ に収めます。$B$ は `numeric_limits<T>::max()/2` です。空区間は長さの増減 0 で、`covered` は真、`covered_by` は番兵 `{-B,-B}` を返します。変更部分は左端の昇順で返します。

## 計算量・依存関係

保持領域は $O(n)$ です。変更区間を返す操作の出力領域は $O(k+1)$ です。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
