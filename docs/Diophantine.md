---
title: 一次不定方程式の解の個数
documentation_of: //Diophantine.hpp
library_category: math/number_theory
---

指定した長方形内で $ax+by=c$ を満たす整数点を数えます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "Diophantine.hpp"
int main(){
    long long ans = Diophantine::count(1,1,3,0,3,0,3);
    assert(ans == 4);
    cout << ans << '\n';
}
```

引数と返り値は `long long` です。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `Diophantine::count(a,b,c,lx,rx,ly,ry)` | 閉区間 `lx <= x <= rx`、`ly <= y <= ry` 内の解数 | 係数がともに非零なら $$O(\log\min(\lvert a\rvert,\lvert b\rvert))$$、片方が 0 なら $$O(1)$$ |

空範囲では 0 です。係数が両方 0 の場合、`c == 0` なら長方形内の全格子点の個数、そうでなければ 0 を返します。解数が型に収まらなければ `std::overflow_error` を投げます。

## 計算量・依存関係

作業領域は互除法の再帰深さに比例します。`__int128_t` を使用します。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
