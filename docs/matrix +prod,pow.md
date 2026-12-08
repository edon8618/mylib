---
title: 半環上の行列積と累乗
documentation_of: //matrix +prod,pow.hpp
library_category: math/linear_algebra
---

積和や min-plus など、指定した半環演算で行列積と累乗を求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include <atcoder/modint>
using mint = atcoder::modint998244353;
using ll = long long;
#include "matrix +prod,pow.hpp"
struct Semiring {
    using T = mint;
    static T add(T a,T b){ return a+b; }
    static T mul(T a,T b){ return a*b; }
    static T zero(){ return 0; }
    static T one(){ return 1; }
};
int main(){
    Matrix<Semiring> a(2,2);
    a.val = {{1,1},{1,0}};
    auto b = a.pow(5);
    assert(b.val[0][1] == 5);
    cout << b.val[0][1].val() << '\n';
}
```

行列の高さを $h$、幅を $w$、積の右行列の幅を $z$、正方行列の一辺を $n$ とします。各成分演算は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `Matrix<S>(h,w)` | 加法単位元で埋めた行列を作る | $$O(hw+h)$$ |
| `Matrix<S>::eye(n)` | 単位行列を返す | $$O(n^2)$$ |
| `a * b` | 行列積を `Matrix<S>` で返す | $$O(hwz+hz+h)$$ |
| `a * v` | 列ベクトルとの積を `vector<S::T>` で返す | $$O(hw+h)$$ |
| `pow(k)` | 非負の `long long` 指数による正方行列の累乗 | $$O(n^3\log(k+1)+n^2)$$ |

`S` は成分型 `T` と静的関数 `add(T,T), mul(T,T), zero(), one()` を定義します。加法は可換モノイド、乗法はモノイドで分配律と零元の吸収律を満たします。乗算では左の成分、右の成分をその順に `mul` に渡します。各次元は非負とします。行列積は左の幅と右の高さ、ベクトル積はベクトル長と行列幅を一致させます。成分 `val[i][j]` は 0 始まりで、公開寸法 `h,w` と一致する形に保ちます。指数 0 では単位行列です。

## 計算量・依存関係

行列の保持領域は $O(hw+h)$、累乗の追加領域は $O(n^2)$ です。使用例では係数型として ACL の modint を使います。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 AtCoder Library（ACL）を使用します。 事前定義が必要な名前は `ll` です。 使用例は GNU C++17 で実行できます。
