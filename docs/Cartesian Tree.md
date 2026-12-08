---
title: Cartesian Tree
documentation_of: //Cartesian Tree.hpp
library_category: tree/construction
---

添字を中順巡回順とし、値がヒープ順序を満たす二分木を構築します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "Cartesian Tree.hpp"
int main(){
    CartesianTree<long long> ct(vector<long long>{3,1,2});
    assert(ct.root == 1 && ct.L[1] == 0 && ct.R[1] == 2);
    cout << ct.root << '\n';
}
```

列の長さを $n$ とし、比較は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `CartesianTree<T>(a,comp=std::less<T>())` | `vector<T>` から構築。既定は最小ヒープ | $$O(n)$$ |
| `root`, `P[i]`, `L[i]`, `R[i]` | 根・親・左の子・右の子の添字を `int` で取得 | $$O(1)$$ |

比較は狭義弱順序とし、最大ヒープには `std::greater<T>()` を渡します。同値の場合は左側の添字を優先します。添字は 0 始まりで、親・子がなければ `-1` です。空列では配列が空で `root == 0` です。

## 計算量・依存関係

保持領域・作業領域ともに $O(n)$ です。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
