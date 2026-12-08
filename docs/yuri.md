---
title: 有理数
documentation_of: //yuri.hpp
library_category: math/arithmetic
---

分母を正に保ち、約分済みの有理数で四則演算と比較を行います。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "yuri.hpp"
int main(){
    yuri a(1,2), b(1,3);
    assert(a + b == yuri(5,6));
    cout << a + b << '\n'; // 5/6
}
```

約分前の分子・分母の絶対値の最大を $B$ とし、固定幅演算は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `yuri(si=0,bo=1)` | `__int128_t` の分子と分母から構築 | $$O(\log B)$$ |
| `a+b`, `a-b`, `a*b`, `a/b` | 演算結果を `yuri` で返す | $$O(\log B)$$ |
| `a == b`, `a != b`, `a < b`, `a <= b`, `a > b`, `a >= b` | 大小・等値を `bool` で返す | $$O(1)$$ |
| `abs(a)` | 絶対値を `yuri` で返す | $$O(\log B)$$ |
| `out << a` | 整数または「分子/分母」を出力し `ostream&` を返す | 出力文字数に比例 |

分母は非零とし、0 による除算を避けます。約分前の演算は `__int128_t` に、約分後の分子・分母（公開メンバ `bunsi,bunbo`）は `long long` に収めます。`abs` に `LLONG_MIN` の分子を渡さないでください。

## 計算量・依存関係

保持領域・作業領域は $O(1)$ です。GCC/Clang の 128 bit 整数拡張を使用します。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 事前定義が必要な名前は `ll` です。 使用例は GNU C++17 で実行できます。
