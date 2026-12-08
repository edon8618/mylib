---
title: 固定個数の部分和と添字の復元
documentation_of: //KSum.hpp
library_category: sequence/subset_sum
---

非負整数列から異なる添字をちょうど指定個数だけ選び、目標和が作れるか調べます。一度の前計算で指定上限までの和を問い合わせられます。

```cpp
#include "fps/fps.hpp"
#include "KSum.hpp"
#include <cassert>
#include <vector>

int main() {
    std::vector<int> a = {2, 2, 5};
    ksum::WeightedKSum sums(a, 2, 10, 12345);
    assert(sums.exists(4));
    assert(!sums.exists(6));
    auto ids = sums.witness(4);
    assert(ids.size() == 2 && ids[0] != ids[1]);
    assert(a[ids[0]] + a[ids[1]] == 4);
}
```

列長を $n$、選択個数を $k$、和の上限を $U$、$L$ を $2U+1$ 以上の最小の 2 冪、問い合わせの和を $s$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `ksum::WeightedKSum(a,k,limit,seed=ksum::random_seed())` | 長さ `limit+1` の乱択評価を前計算 | $$O(n+U+nk+kL\log L+k^2L)$$ |
| `ksum::random_seed()` | 実行時の seed を `uint64_t` で生成 | 列長に対して $$O(1)$$ |
| `k()`, `limit()` | 選択個数・和の上限を `int` で返す | $$O(1)$$ |
| `fingerprints()` | 全評価を `const fps&` で返す | $$O(1)$$ |
| `fingerprint(sum)` | 指定和の評価を `mint` で返す。範囲外は 0 | $$O(1)$$ |
| `exists(sum)` | 評価が非零かを `bool` で返す | $$O(1)$$ |
| `witness(sum)` | 非零評価なら、解の異なる 0 始まり添字を `vector<int>` で返す | $$O(nk^2+kL\log L+k^2s)$$ |

`a` は各要素を `long long` に変換できる `vector` とし、非負整数値を渡します。同じ値や 0 も使えます。`k,limit` は非負の `int`、$k<998244353$ とし、NTT を使う場合は $L\le 2^{23}$ が必要です。`k == 0` なら和 0 だけが成立します。`k > n` なら全評価は 0 です。

非零評価は解の存在を保証します。解があっても評価が 0 になることがあり、独立一様な有限体の重みを仮定した 1 問い合わせの偽陰性確率の上界は $k/998244353$ です。実装は擬似乱数を使い、全問い合わせで重みを共有します。`witness` は評価 0 でも空を返すため、空集合による解とは `exists` で区別します。

## 計算量・依存関係

保持・構築領域は $O(n+U+kL)$、復元の追加領域は $O(n+L+k(s+1))$ です。先に qandori の `fps/fps.hpp` を読み込みます。

qandori/cp-library の FPS（法 $998244353$）を先に読み込みます。対象リビジョンは `e2a1b76404b44706026ab3fdf739c72d7fd77f5a` です。ACL の `mint` を同名で定義すると衝突します。 使用例は GNU C++20 で実行できます。
