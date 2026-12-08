---
title: Segment Tree Beats
documentation_of: //SegtreeBeats.hpp
library_category: data_structure/range_query
---

区間加算、各要素の上限・下限による切り詰め、区間和を扱います。

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#include "SegtreeBeats.hpp"
int main(){
    SegTreeBeats seg(vector<long long>{1,5,9});
    seg.apply_chmin(0,3,6); seg.apply_chmax(0,2,3); seg.apply_add(1,3,1);
    assert(seg.query_sum(0,3) == 16); // 3,6,7
    cout << seg.query_sum(0,3) << '\n';
}
```

配列長を $n$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `SegTreeBeats(const vector<long long>& a)` | 初期配列から構築 | $$O(n)$$ |
| `apply_chmin(l,r,x)` | 各要素を `min(a[i],x)` に更新 | 1 回の最悪 $$O(n)$$ |
| `apply_chmax(l,r,x)` | 各要素を `max(a[i],x)` に更新 | 1 回の最悪 $$O(n)$$ |
| `apply_add(l,r,x)` | 各要素へ `x` を加算 | $$O(\log n)$$ |
| `query_sum(l,r)` | 和を `long long` で返す | $$O(\log n)$$ |

添字は 0 始まりで、区間は `0 <= l <= r <= n` の半開区間です。値・タグは番兵（±2×10^18）と衝突させず、和や差、区間長との積を `long long` に収めます。ノードや再帰補助関数は内部用です。

## 計算量・依存関係

保持領域は $O(n)$ です。更新を混在させた操作列の厳密な償却上界は未確認です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 事前定義が必要な名前は `ll` です。 使用例は GNU C++17 で実行できます。
