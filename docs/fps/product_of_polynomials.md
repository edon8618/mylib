---
title: 複数多項式の積
documentation_of: //fps/product_of_polynomials.hpp
library_category: fps/product
---

係数列の短いものから組み合わせ、複数の多項式の積を求めます。

```cpp
#include "fps/fps.hpp"
#include "fps/product_of_polynomials.hpp"
#include <cassert>

int main() {
    auto product = product_of_polynomials({{1, 1}, {1, 2}, {3}});
    assert((product == fps{3, 9, 6}));
}
```

多項式数を $k$、全入力の係数数の総和を $L$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `product_of_polynomials(vector<fps> polys)` | 全要素の積を `fps` で返す | $$O((L+k)\log(L+k+2)\log(k+2))$$ |

空の多項式列の積は `{1}` です。空の FPS を含む積は空になります。それ以外の出力長は $L-k+1$ です。末尾の 0 も保持します。入力列は値渡しで、コピーを省く場合は `std::move(polys)` を渡します。各配列長を `int` に収め、各乗算に必要な変換長は $2^{23}$ 以下に収めます。

## 計算量・依存関係

保持する係数と補助データは $O(L+k)$ で、表は保守的な上界です。先に qandori の `fps/fps.hpp` を読み込みます。

qandori/cp-library の FPS（法 $998244353$）を先に読み込みます。対象リビジョンは `e2a1b76404b44706026ab3fdf739c72d7fd77f5a` です。ACL の `mint` を同名で定義すると衝突します。 使用例は GNU C++20 で実行できます。
