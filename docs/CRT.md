---
title: 中国剰余定理
documentation_of: //CRT.hpp
library_category: math/number_theory
---

2 本の合同式を合成します。法が互いに素でない場合も扱います。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "CRT.hpp"
int main(){
    auto [r,m] = CRT(2LL,3LL,3LL,5LL);
    assert(r == 8 && m == 15);
    cout << r << ' ' << m << '\n';
}
```

固定幅整数の演算は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `safe_mod(T a,T m)` | 剰余を $$[0,m)$$ に正規化した `T` | $$O(1)$$ |
| `CRT(T r1,T m1,T r2,T m2)` | 最小非負解と法の最小公倍数を `pair<T,T>` で返す。解なしは `{0,0}` | $$O(\log\min(m_1,m_2))$$ |

型は符号付き整数、`__int128_t`、または Boost の `cpp_int` に揃えます。法は正で、違反時は `std::invalid_argument` を投げます。有界型の中間値が範囲を超えると、最終結果が収まる場合でも `std::overflow_error` を投げます。

## 計算量・依存関係

作業領域は互除法の再帰深さに比例します。多倍長整数では各演算の費用が別途かかります。GCC/Clang のオーバーフロー検査組み込み関数を使用します。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
