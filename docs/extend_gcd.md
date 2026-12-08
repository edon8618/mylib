---
title: 拡張ユークリッド互除法
documentation_of: //extend_gcd.hpp
library_category: math/number_theory
---

整数 $a,b$ に対して $ax+by=d$ を満たす係数を求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "extend_gcd.hpp"
int main(){
    long long x, y;
    long long g = extend_gcd(30LL, 18LL, x, y);
    assert(g == 6 && 30*x + 18*y == g);
    cout << g << '\n';
}
```

固定幅整数の演算を定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `extend_gcd(T a,T b,T& x,T& y)` | 係数を参照に書き込み、互除法の終端値を `T` で返す | 非零なら $$O(\log\min(\lvert a\rvert,\lvert b\rvert))$$、片方が 0 なら $$O(1)$$ |

全引数を同じ符号付き整数型にします。非負入力なら非負の最大公約数を返します。負数を含む場合、返り値の符号は互除法の終端値に従います。両方 0 なら `d=0, x=1, y=0` です。除算と係数計算の中間値も型に収めます。

## 計算量・依存関係

作業領域は再帰深さに比例します。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
