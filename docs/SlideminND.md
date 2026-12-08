---
title: 多次元スライド最小値
documentation_of: //SlideminND.hpp
library_category: sequence/sliding_window
---

入れ子の配列で、各軸に指定した幅を持つ窓の最小値を求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "SlideminND.hpp"
int main(){
    vector<vector<long long>> a = {{4,3,2},{1,5,6},{7,0,8}};
    auto b = slide_min(a,{2,2});
    assert((b == vector<vector<long long>>{{1,2},{0,0}}));
    cout << b[0][0] << '\n'; // 1
}
```

次元数を $d$、入力の全要素数を $m$ とし、末端型の比較とコピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `slide_min(const NestedVec& arr,const vector<ll>& window)` | 同じ入れ子型で各窓の最小値を返す | $$O(dm+d^2)$$ |

`NestedVec` は矩形状の入れ子 `vector` で、全軸が非空とし、末端型は `>=` で比較できるものを使います。`window[i]` は外側から数えた軸 `i` の窓幅で、1 以上その軸長以下です。返り値の軸長は元の軸長から窓幅を引いて 1 を足した値です。平坦化した添字と要素数を `int` に収めます。

## 計算量・依存関係

固定次元では時間 $O(m)$ です。作業領域は $O(m+d)$ と入れ子配列の管理領域です。`SlideMinND` 名前空間の平坦化などは内部用です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 事前定義が必要な名前は `ll` です。 使用例は GNU C++17 で実行できます。
