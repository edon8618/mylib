---
title: 素数判定・素因数分解・原始根
documentation_of: //number-theory.hpp
library_category: math/number_theory
---

64 bit 整数の素数判定、乱択による素因数分解、原始根の判定と探索を行います。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "number-theory.hpp"
int main(){
    assert(nt::is_prime(998244353));
    auto fs = nt::factor(360);
    assert((fs == vector<nt::u64>{2,2,2,3,3,5}));
    assert(nt::is_primitive_root(3,998244353));
    cout << fs.size() << '\n'; // 6
}
```

入力を $n$、累乗の指数を $e$、素数を $p$、$p-1$ の相異なる素因数の個数を $k$、原始根探索で試す候補数を $c$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `nt::mul_mod(a,b,mod)` | 128 bit 積の剰余を `nt::u64` で取得 | $$O(1)$$ |
| `nt::pow_mod(a,e,mod)` | 累乗の剰余を `nt::u64` で取得 | $$O(\log(e+1))$$ |
| `nt::is_prime(n)` | 64 bit 整数の素数判定を `bool` で返す | $$O(\log n)$$ |
| `nt::factor(n)` | 重複込み昇順の素因数列を `vector<u64>` で返す | 乱択リトライ。厳密な上界は未確認 |
| `nt::factor_count(n)`, `nt::distinct_prime_factors(n)` | 素数と指数の組の列、または異なる素因数を昇順で返す | 因数分解と結果の走査 |
| `nt::is_primitive_root(g,p,pf)` | `p-1` の素因数集合 `pf` を用いて原始根を判定 | $$O(k\log p)$$ |
| `nt::is_primitive_root(g,p)` | `p-1` を分解して原始根を判定 | 分解時間と $$O(k\log p)$$ |
| `nt::primitive_root(p)` | 昇順探索で最小の原始根を `u64` で返す | 分解時間と $$O(ck\log p)$$ |

`u64` は `uint64_t` です。剰余演算の法は正、原始根の法は素数とし、`pf` には `p-1` の全ての相異なる素因数を渡します。分解は `n <= 1` で空、原始根は `p == 2` で 1 です。原始根判定の候補は通常 `1 <= g < p` を指定します。法 2 では奇数を真と判定します。因数分解の Pollard Rho では 64 bit 符号なし加算を使います。剰余計算の前に加算がラップしないよう、分解対象は `LLONG_MAX` 以下を目安にします。公開された低水準の乱数・分解ヘルパーは内部用です。

## 計算量・依存関係

分解の領域は因数の個数と再帰深さに依存します。GCC/Clang の `__uint128_t` を使用します。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
