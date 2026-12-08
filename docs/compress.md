---
title: 座標圧縮
documentation_of: //compress.hpp
library_category: sequence/compression
---

値を昇順・重複なしに並べて、値と 0 始まりの順位を相互変換します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#define all(a) (a).begin(), (a).end()
#include "compress.hpp"
int main(){
    Compress<long long> cp;
    vector<long long> a = {100, -5, 100};
    for(long long x : a) cp.add(x);
    cp.build();
    assert(cp.to_idx(100) == 1 && cp.to_val(0) == -5);
    cout << cp.size() << '\n'; // 2
}
```

登録数を $n$ とし、比較とコピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `Compress<T>()` | 空の登録列を作る | $$O(1)$$ |
| `add(x)` | `T` の値を登録 | 償却 $$O(1)$$ |
| `build()` | ソートして重複を除去 | $$O(n\log n)$$ |
| `to_idx(x)` | `x` 以上の最初の位置を `int` で返す。全値より大きければ `size()` | $$O(\log n)$$ |
| `to_val(k)` | 順位 `k` の値を `T` で返す | $$O(1)$$ |
| `size()` | 現在の要素数を `int` で返す | $$O(1)$$ |

`T` はコピー可能で `<` と `==` が整合する型を使います。順位操作は `build()` 後に呼び、追加後は再構築します。`to_val` には有効な順位を渡します。公開配列 `xs` は構築後の値列として参照できます。

## 計算量・依存関係

保持領域は登録数に対して $O(n)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 事前定義が必要な名前は `all` です。 使用例は GNU C++17 で実行できます。
