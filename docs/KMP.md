---
title: KMP の prefix function
documentation_of: //KMP.hpp
library_category: string/matching
---

各接頭辞について、真の接頭辞かつ接尾辞である最長の長さを求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "KMP.hpp"
int main(){
    auto pi = KMP("ababa");
    assert((pi == vector<int>{0, 0, 1, 2, 3}));
    cout << pi.back() << '\n'; // 3
}
```

文字列の長さを $n$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `KMP(const string& s)` | 各位置までの prefix function を `vector<int>` で返す | $$O(n)$$ |

添字は 0 始まりで、要素 `i` は `s[0..i]` に対応します。空文字列では空配列を返します。パターンと検索対象を連結する場合は、どちらにも現れない区切り文字を使います。

## 計算量・依存関係

文字列長は `int` に収めます。出力は $O(n)$、追加作業領域は $O(1)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
