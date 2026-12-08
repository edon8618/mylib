---
title: 疎多項式の積の冪
documentation_of: //fps/sparse_pow_mul.hpp
library_category: fps/power
---

疎な 2 多項式から $f(x)^n g(x)^m \bmod x^{\mathrm{deg}}$ の係数列を求めます。

```cpp
#include "fps/fps.hpp"
#include "fps/sparse_pow_mul.hpp"
#include <cassert>

int main() {
    auto coefficients = sparse_pow_mul(fps{1, 1}, 2, fps{1, -1}, -1, 5);
    assert((coefficients == fps{1, 3, 4, 4, 4}));
}
```

入力長を $F,G$ とし、先頭の冪をくくり出した後の出力長を $D$、必要な非零項の組数を $P$、漸化式に使う非零項数を $K$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `sparse_pow_mul(const fps& f,long long n,const fps& g,long long m,int deg)` | 長さ `deg` の `fps` を返す | $$O(F+G+P\log(P+2)+D(K+1)+\log(\lvert n\rvert+2)+\log(\lvert m\rvert+2))$$ |

指数は `long long` 全域を扱えます。0 乗は零多項式でも 1 です。負指数の底は非零定数項を持つことが必要で、ローラン級数の相殺は対象外です。正指数の零多項式を含むと長さ `deg` の零列になります。`0 <= deg < 998244353` とし、負指数の前提と合わせて違反時は `invalid_argument` を投げます。`deg == 0` でも先に検査し、条件を満たせば空列です。

## 計算量・依存関係

必要な非零項数を $K_f,K_g$ とすると $P=K_fK_g$、$K=O(\min(P,D))$ です。追加領域は $O(\mathrm{deg}+K_f+K_g+\min(P,D))$ です。先に qandori の `fps/fps.hpp` を読み込みます。シフトの計算に `__int128` を使います。

qandori/cp-library の FPS（法 $998244353$）を先に読み込みます。対象リビジョンは `e2a1b76404b44706026ab3fdf739c72d7fd77f5a` です。ACL の `mint` を同名で定義すると衝突します。 使用例は GNU C++20 で実行できます。
