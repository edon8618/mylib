---
title: 永続セグメント木
documentation_of: //persistant_segtree.hpp
library_category: data_structure/range_query
---

1 点更新で新しい版を追加し、任意の版で区間集約を取得します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "persistant_segtree.hpp"
long long op(long long a,long long b){ return a+b; }
long long e(){ return 0; }
int main(){
    persistent_segtree<long long,op,e> seg(vector<long long>{1,2,3});
    long long v1 = seg.set(1,10,0);
    assert(seg.prod(0,3,0) == 6 && seg.all_prod(v1) == 14);
    assert(seg.max_right(0,[](long long sum){ return sum<=10; },v1) == 1);
    cout << seg.all_prod(v1) << '\n';
}
```

要素数を $n$、更新回数を $u$ とし、値のコピーと演算・述語は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `persistent_segtree()` | 空の初期版を作る | $$O(1)$$ |
| `persistent_segtree(n)`, `persistent_segtree(vector<S>)` | 単位元で埋めた列または指定配列で版 0 を作る | $$O(n)$$ |
| `version()` | 最新版番号を `int` で返す | $$O(1)$$ |
| `set(pos,x,ver=-1)` | 指定版から派生する新版を作り番号を `int` で返す | 償却 $$O(\log n)$$ |
| `get(pos,ver=-1)`, `prod(l,r,ver=-1)` | 位置の値・区間の集約を `S` で返す | $$O(\log n)$$ |
| `all_prod(ver=-1)` | 全区間の集約を `S` で返す | $$O(1)$$ |
| `max_right(l,f,ver=-1)`, `max_right<f>(l,ver=-1)` | 区間を右へ伸ばし `f` が真の最大の右端を返す | $$O(\log n)$$ |
| `min_left(r,f,ver=-1)`, `min_left<f>(r,ver=-1)` | 区間を左へ伸ばし `f` が真の最小の左端を返す | $$O(\log n)$$ |

`persistent_segtree<S,op,e>` の `op` は左から右の順に適用する結合演算で、`e()` は両側単位元です。添字は 0 始まりで、区間は半開です。`ver=-1` は常に呼び出し時の最新版です。境界探索の返り値は `int` で、`f(e()) == true` かつ区間を広げたとき真から偽への単調性が必要です。

## 計算量・依存関係

確保量は $O(n+u\log n)$ です。ノードを解放するデストラクタがないため、インスタンス破棄後もノード領域が残ります。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
