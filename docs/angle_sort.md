---
title: 偏角ソート
documentation_of: //angle_sort.hpp
library_category: integer_geometry/order
---

整数ベクトルを正の x 軸から反時計回りの偏角で比較します。

```cpp
#include <algorithm>
#include <cassert>
#include <vector>
using ll = long long;
#include "angle_sort.hpp"

int main() {
    std::vector<Angle> points{{-1, 0}, {0, -1}, {0, 1}, {1, 0}};
    std::sort(points.begin(), points.end());
    assert(points[0] == Angle(1, 0));
    assert(points[1] == Angle(0, 1));
}
```

各座標は `long long` です。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `Angle(x=0,y=0)` | 公開座標 `x,y` を指定して構築 | $$O(1)$$ |
| `a < b`, `a == b` | 偏角の大小・一致を `bool` で返す | $$O(1)$$ |

比較前に零ベクトルを除きます。同じ向きなら長さに関係なく等しいと判定します。座標の積は `long long` に収めます。

## 計算量・依存関係

1 要素の保持領域は $O(1)$ です。$n$ 個を `std::sort` すると $O(n\log n)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 事前定義が必要な名前は `ll` です。 使用例は GNU C++17 で実行できます。
