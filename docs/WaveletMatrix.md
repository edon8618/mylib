---
title: Wavelet Matrix と区間種類数
documentation_of: //WaveletMatrix.hpp
library_category: data_structure/range_query
---

静的配列で区間順位、値域の個数、前後の値、種類数を調べます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "WaveletMatrix.hpp"
int main(){
    vector<long long> a = {-5,3,3,10};
    CompressedWaveletMatrix<long long> wm(a);
    RangeDistinctQuery<long long> rdq(a);
    assert(wm.kth_smallest(0,4,1) == 3);
    assert(wm.range_freq(0,4,0,10) == 2);
    assert(rdq.query(0,4) == 3);
    cout << wm.prev_value(0,4,10) << '\n'; // 3
}
```

長さを $n$、ビット幅を $B=\texttt{MAXLOG}$、相異なる値数を $d$ とします。下表の $Q$ は、生の版で $O(B)$、座標圧縮版で $O(B+\log d)$ です。値の比較・コピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `WaveletMatrix<T,MAXLOG>(v)` | 非負整数配列から構築 | $$O(nB)$$ |
| `CompressedWaveletMatrix<T,MAXLOG=20>(v)` | 座標圧縮して構築 | $$O(n\log n+nB)$$ |
| 上記 2 型の既定コンストラクタ | 未構築のオブジェクトを作る | $$O(1)$$ |
| `access(i)`, `kth_smallest(l,r,k)`, `kth_largest(l,r,k)` | 位置の値、または区間で小さい方・大きい方から第 `k` 位の値を `T` で返す | $$O(B)$$ |
| `rank(l,r,x)` | 区間内の `x` の出現数を `int` で返す | $$Q$$ |
| `rank_less_than(l,r,upper)`, `range_freq(l,r,lower,upper)` | 上限未満、または値域 $$[lower,upper)$$ の要素数を `int` で返す | $$Q$$ |
| `prev_value(l,r,upper)`, `next_value(l,r,lower)` | 上限未満の最大値、下限以上の最小値を `T` で返す。不在は `T(-1)` | $$Q$$ |
| `RangeDistinctQuery<T>()` | 未構築で初期化 | $$O(1)$$ |
| `RangeDistinctQuery<T>(a,use_ignore=false,ignore_val=T())` | 指定値を任意で除外して種類数の前計算 | $$O(n\log n)$$ |
| `query(l,r)`, `get_prev(i)`（種類数版） | 区間の種類数、または同値の直前の位置を `int` で返す | 順に $$O(\log n)$$、$$O(1)$$ |
| `BitVector()` | 未構築で初期化 | $$O(1)$$ |
| `BitVector(n)`, `build()` | 全ビット 0 の列を作る、または累積個数を前計算 | $$O(\lceil n/64\rceil)$$ |
| `set(i)`, `rank1(i)`, `rank0(i)` | ビットを 1 に設定、または $$[0,i)$$ の 1・0 の個数を `int` で返す | $$O(1)$$ |

添字・順位は 0 始まりで、区間は `0 <= l <= r <= n`、順位は `0 <= k < r-l` です。生の版の `T` は `bool` を除く整数型で、$1\le B\le\texttt{numeric\_limits<T>::digits}$ とし、値は $[0,2^B)$ に収めます。圧縮版は大小・等値比較可能な型を使い、$d\le 2^B$ が必要です。圧縮版の前後検索で `T(-1)` が実値の場合は、個数の問い合わせで不在と区別します。種類数版では未出・無視された値の `get_prev` は `-1` です。内部の圧縮配列の異なる値数は $2^{20}$ 以下とします。既定構築のまま問い合わせず、長さを指定した `BitVector` は `set` の後に `build()` してから rank を使います。

## 計算量・依存関係

生の版の保持領域は $O(B(\lceil n/64\rceil+1))$、圧縮版では座標表が $O(d)$ 加わります。構築の一時領域は $O(n)$、種類数版の保持領域は $O(n)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
