---
title: 二項係数の比較用実装（Barrett 乗算）
documentation_of: //tests/bench_reference/binomial_original.hpp
library_category: development/benchmark
---

二項係数のベンチマークで使う比較実装です。各素数冪は 32 bit に収め、試し割りの判定に使う積も型に収めます。法・上限の妥当性は呼び出し側で確認します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "tests/bench_reference/binomial_original.hpp"
int main(){
    ArbitraryModBinomial comb(12,100);
    assert(comb.nCr(6,3) == 8);
    cout << comb.nCr(6,3) << '\n';
}
```

法を $m=\prod_i p_i^{e_i}$、素数冪を $q_i=p_i^{e_i}$、種類数を $k$、前計算上限を $N$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `ArbitraryModBinomial(m,n_max)` | 法 `m`、上限 `n_max` で前計算 | $$O(\sqrt m+\sum_i\min(N,q_i)+k\log m)$$ |
| `nCr(n,r)` | 二項係数の剰余を `long long` で返す | $$O(\sum_i(\log(n+1)/\log p_i+\log q_i))$$ |

引数は `long long` です。`m > 0`、`n_max >= 0` が必要です。法 1 や `n < 0`、`r < 0`、`r > n` は 0 です。それ以外で `n > n_max` は `std::invalid_argument` になります。各素数冪の前計算長が 20,000,000 を超えると `std::runtime_error` を投げます。 同名クラスを定義するため、翻訳単位ごとに本体または比較実装の 1 本だけを一度読み込みます。通常の利用は [任意 mod の二項係数](../../ArbitraryModBinomial.md) を参照してください。

## 計算量・依存関係

保持領域は $O(\sum_i(\min(N,q_i)+e_i))$ です。GCC/Clang の 128 bit 整数拡張を使用します。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
