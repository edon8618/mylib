---
title: 整数除算の切り上げ・切り下げ
documentation_of: //floor ceil.hpp
library_category: math/integer
---

符号付き整数の商を数学的に切り上げ・切り下げします。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "floor ceil.hpp"
int main(){
    assert(floor(-7LL, 3LL) == -3);
    assert(ceil(-7LL, 3LL) == -2);
    cout << ceil(7LL, 3LL) << '\n'; // 3
}
```

引数と返り値は `long long` です。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `ceil(a,b)` | $$\lceil a/b\rceil$$ を返す | $$O(1)$$ |
| `floor(a,b)` | $$\lfloor a/b\rfloor$$ を返す | $$O(1)$$ |

除数が 0 なら `std::invalid_argument`、`LLONG_MIN / -1` なら `std::overflow_error` を投げます。

## 計算量・依存関係

追加領域は $O(1)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 事前定義が必要な名前は `ll` です。 使用例は GNU C++17 で実行できます。
