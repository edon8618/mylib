---
title: 接尾辞配列と LCP・部分列比較
documentation_of: //SA+LCP+RMQ.hpp
library_category: string/substring
---

接尾辞配列と LCP を前計算し、部分列の辞書順比較とパターンの出現位置の範囲検索を行います。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "SA+LCP+RMQ.hpp"
int main(){
    SALCPRMQ<string> sa("banana");
    assert(sa.get_lcp(1,3) == 3);
    assert(sa.compare_substr(1,4,3,6) == 0);
    cout << sa.count_occurences(string("ana")) << '\n'; // 2
}
```

対象列の長さを $n$、パターン長を $m$ とし、要素の比較は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `SALCPRMQ<T_string>(s)` | 対象列から前計算 | $$O(n\log n)$$ |
| `get_lcp(i,j)` | 位置 `i,j` の接尾辞の最長共通接頭辞長を `int` で返す | $$O(1)$$ |
| `compare_substr(l1,r1,l2,r2)` | 2 つの半開区間を辞書順比較し、小・等・大を `-1/0/1` で返す | $$O(1)$$ |
| `lower_bound(pattern)`, `upper_bound(pattern)` | パターンを接頭辞に持つ接尾辞の順位区間の両端を `int` で返す | $$O(m\log n)$$ |
| `count_occurences(pattern)` | パターンの出現数を `int` で返す | $$O(m\log n)$$ |

対象は非空の `string` または順序比較できる要素の `vector` です。文字列は ASCII など、ACL の接尾辞構築と `char` 比較の順序が一致する値を使います。検索パターンも非空とし、`size()` と添字でアクセスできる比較可能な列を渡します。添字は 0 始まりで、区間の開始位置は `n` 未満です。公開配列 `sa[k]` は順位 `k` の接尾辞の開始位置、`isa[i]` は位置 `i` の順位、`lcp[k]` は順位 `k` とその次の接尾辞間の LCP です。前計算した配列と対象列を参照用に扱います。

## 計算量・依存関係

保持領域は $O(n\log n)$ です。ヘッダーは ACL の `atcoder/string` を使用します。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
