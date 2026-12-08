---
title: スターリング数
documentation_of: //fps/stirling_number.hpp
library_category: fps/combinatorics
---

第 1 種・第 2 種スターリング数について、行または列を一括で求めます。

```cpp
#include "fps/taylor_shift.hpp"
#include "fps/stirling_number.hpp"
#include <cassert>

int main() {
    assert((stirling2_n_fix(4) == fps{0, 1, 7, 6, 1}));
    assert((stirling1_k_fix(2, 4) == fps{0, 0, 1, 3, 11}));
}
```

行の添字を $n$、列の添字を $k$、列の出力長を $N=max\_n+1$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `stirling1_n_fix(int n,bool signed_res=false)` | 第 1 種の行を `fps` で返す | $$O(n\log n)$$ |
| `stirling2_n_fix(int n)` | 第 2 種の行を `fps` で返す | $$O(n\log n)$$ |
| `stirling1_k_fix(int k,int max_n,bool signed_res=false)` | 第 1 種の列を `fps` で返す | $$O(N\log N+\log(k+1))$$ |
| `stirling2_k_fix(int k,int max_n)` | 第 2 種の列を `fps` で返す | $$O(N\log N+\log(k+1))$$ |

行は `k=0..n`、列は `n=0..max_n` の順です。第 1 種は既定で置換のサイクル数に対応する符号なしの値で、`signed_res=true` では $(-1)^{n-k}$ を掛けます。第 2 種は非空集合への分割数です。両種とも `(0,0)` は 1、`k > max_n` の列は全て 0、`k == 0` の列は `{1,0,...}` です。添字は非負で、`n,max_n` は法未満とし、違反時は `invalid_argument` を投げます。

## 計算量・依存関係

追加領域は行で $O(n)$、列で $O(N)$ です。先に qandori の `fps/taylor_shift.hpp` を読み込み、各演算を依存先の変換長の上限内に収めます（出力長 $2^{22}$ 以下が目安です）。

qandori/cp-library の FPS（法 $998244353$）を先に読み込みます。対象リビジョンは `e2a1b76404b44706026ab3fdf739c72d7fd77f5a` です。ACL の `mint` を同名で定義すると衝突します。 使用例は GNU C++20 で実行できます。
