---
title: Binary Trie
documentation_of: //binarytrie.hpp
library_category: data_structure/associative
---

整数の多重集合に対し、指定値との XOR を取った順で順位・個数を求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "binarytrie.hpp"
int main(){
    BinaryTrie<long long, 30> bt;
    bt.insert(1); bt.insert(4); bt.insert(4);
    assert(bt.get_min(3) == 2);
    assert(bt.count_less_than(0, 4) == 1);
    bt.erase(4);
    cout << bt.get_kth(1) << '\n'; // 4
}
```

ビット幅を $B=\texttt{MAX\_LOG}$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `BinaryTrie<T=long long,MAX_LOG=60>()` | 空で構築 | $$O(1)$$ |
| `insert(val,k=1)` | 値を `k` 個追加 | 償却 $$O(B)$$ |
| `erase(val,k=1)` | 値を `k` 個削除。不足時は無操作 | $$O(B)$$ |
| `count_exact(val)`, `size()` | 値の出現数・全要素数を `int` で返す | 順に $$O(B)$$、$$O(1)$$ |
| `get_kth(k,xor_val=0)` | XOR 後の小さい方から 0 始まりで第 `k` 位の値を `T` で返す | $$O(B)$$ |
| `get_min(xor_val=0)`, `get_max(xor_val=0)` | XOR 後の最小値・最大値を `T` で返す | $$O(B)$$ |
| `count_less_than(x,limit)` | `(登録値 XOR x) < limit` の個数を `int` で返す | $$O(B)$$ |

`T` は `bool` を除く整数型で、ビット幅は正かつ `numeric_limits<T>::digits` 以下です。登録値と XOR マスクは $[0,2^B)$ に収めます。追加数は非負とし、削除数は正を指定します。特に未登録値に対する `erase(val,0)` は未確保の経路に進むため、0 個の削除は呼び出し側で省略します。個数は `int` に収めます。`get_*` には有効な順位が必要です。元の値は戻り値とマスクを再度 XOR して取得できます。`count_less_than` は上限が 0 以下なら 0、型で表せる上限が $2^B$ 以上なら全要素数を返します。

## 計算量・依存関係

削除してもノードは残ります。これまでに登録した異なる値の数を $d$ とすると保持領域は $O(dB)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
