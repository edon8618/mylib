---
title: Hilbert 順序
documentation_of: //Hilbert Curve.hpp
library_category: geometry/order
---

正方格子の点を Hilbert 曲線上の訪問順に変換します。

```cpp
#include <cstdint>
#include <cassert>
#include "Hilbert Curve.hpp"

int main() {
    assert(hilbert_order(0, 0, 1, 0) == 0);
    assert(hilbert_order(1, 0, 1, 0) == 1);
    assert(hilbert_order(1, 1, 1, 0) == 2);
}
```

格子の一辺を $2^p$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `hilbert_order(int x,int y,int pow,int rotate)` | 点の 0 始まりの順位を `int64_t` で返す | $$O(p)$$ |

`pow=p` は 0 以上 31 以下、`x,y` は $[0,2^p)$ とします。`rotate` は 0 から 3 の初期回転で、通常は 0 を指定します。

## 計算量・依存関係

作業領域は再帰領域の $O(p)$ です。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
