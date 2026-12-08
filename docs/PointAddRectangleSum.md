---
title: 点加算・長方形和（オフライン）
documentation_of: //PointAddRectangleSum.hpp
library_category: data_structure/range_query
---

点への重み追加と長方形の問い合わせを登録し、それぞれの時点での和をまとめて求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "PointAddRectangleSum.hpp"
int main(){
    PointAddRectangleSum<long long,long long> ps;
    ps.add_point(1,2,5); ps.add_query(0,4,0,5);
    ps.add_point(3,4,7); ps.add_query(0,4,0,5);
    auto ans = ps.solve();
    assert((ans == vector<long long>{5,12}));
    for(long long x : ans) cout << x << '\n';
}
```

登録操作数を $m$ とし、座標比較と重みの演算は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `PointAddRectangleSum<C=long long,T=long long>()` | 空の操作列を作る | $$O(1)$$ |
| `add_point(x,y,w)` | 座標 `(x,y)` に加える重み `w` を登録 | 償却 $$O(1)$$ |
| `add_query(l,r,d,u)` | 半開長方形 $$[l,r)\times[d,u)$$ の問い合わせを登録 | 償却 $$O(1)$$ |
| `solve()` | 問い合わせを登録順に処理した結果を `vector<T>` で返す | $$O(m\log^2 m)$$ |

`C` は順序付き座標型です。`T` は 0 から構築でき、加減算と単項マイナスを扱える可換加法群とします。`l <= r`、`d <= u` を満たす境界を渡します。同じ座標への追加は全て加算され、各問い合わせに反映されるのはそれ以前の更新です。登録列は `solve` で保持されるため、再計算できます。

## 計算量・依存関係

保持・作業領域は $O(m)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
