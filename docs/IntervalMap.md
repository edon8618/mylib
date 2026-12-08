---
title: 値付き区間の上書き
documentation_of: //IntervalMap.hpp
library_category: data_structure/associative
---

半開区間を値で塗り直し、消えた範囲と値を回収します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "IntervalMap.hpp"
int main(){
    IntervalMap<long long,long long> im(0,10,0);
    auto old = im.assign(2,5,7);
    assert(old.size() == 1 && old[0].l == 2 && old[0].r == 5);
    long long sum = 0;
    for(auto node : im.st) sum += (node.r-node.l)*node.val;
    cout << sum << '\n'; // 21
}
```

区間数を $n$、上書きで消える区間数を $k$ とします。座標の比較と値のコピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `IntervalMap<T,V>(min_val,max_val,default_val)` | 全域を指定値の 1 区間で初期化 | $$O(1)$$ |
| `split(x)` | 境界で分割し、右側区間のイテレータを返す | $$O(\log n)$$ |
| `assign(l,r,val)` | 半開区間を上書きし、切り取った旧区間を `vector<Node>` で返す。各要素は `{l,r,val}` | $$O(\log n+k)$$ |
| `dump()` | 現在の区間を標準出力に表示 | $$O(n)$$ |

`min_val <= l < r <= max_val` とします。`split` は全域内の端点で使い、右端では `st.end()` を返します。隣り合う同じ値の区間は個別に保持します。`V` は既定構築・コピー可能とし、公開集合 `st` は参照用途に使います。`Node` の比較順は左端です。

## 計算量・依存関係

保持領域は $O(n)$、上書きの返却領域は $O(k)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
