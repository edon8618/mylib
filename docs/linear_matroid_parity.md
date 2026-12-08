---
title: 線形マトロイドパリティ
documentation_of: //linear_matroid_parity.hpp
library_category: graph/optimization
---

ベクトルのペアから、選んだペアに属する全ベクトルが線形独立となるように、できるだけ多くのペアを選びます。

```cpp
#include <atcoder/modint>
#include <cassert>
#include "linear_matroid_parity.hpp"

int main() {
    using Mint = atcoder::modint998244353;
    auto get = [](int i, std::vector<Mint>& a, std::vector<Mint>& b) {
        a[0] = 1;
        b[i + 1] = 1;
    };
    auto ans = linear_matroid_parity<Mint>(3, 2, get, true, 12345);
    assert(ans.size == 1 && ans.selected.size() == 1);
}
```

次元を $d$、ペア数を $m$、試行回数を $t$ とし、有限体の演算は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `linear_matroid_parity<Mint>(d,m,get,restore=false,seed=自動,trials=1)` | 密ベクトルのコールバックを使って求解 | $$O(t(md^2+d^3))$$ |
| `linear_matroid_parity_sparse<Mint>(d,m,get,restore=false,seed=自動,trials=1)` | 疎ベクトルのコールバックを使って求解 | $$O(t(md^2+d^3))$$ |

返り値は `LinearMatroidParityResult` です。`size` は求めたペア数、`selected` は `restore=true` で復元する昇順の 0 始まり添字です。復元しない場合は空です。返る解は実行可能ですが、乱択評価の結果により最適値を過小評価することがあります。試行回数は乱択ランク評価の再試行数であり、全処理に対する厳密な失敗確率は未確認です。

`d,m` は非負、`trials` は正とします。各呼び出しの `get(i,a,b)` には密版で長さ `d` の零ベクトル、疎版で空の `vector<pair<int,Mint>>` が渡ります。疎版の座標は 0 始まりで、同じ座標の値は加算されます。コールバックは同じ添字に毎回同じペアを返し、一時配列の参照を保持しません。`Mint` は奇素数体で `mod()`、整数からの構築、四則演算・等値比較が必要です。次元・試行回数の不正値や `mod() <= 2` には `invalid_argument` を投げます。

## 計算量・依存関係

上の時間にはコールバック固有の費用を含めません。疎版の歪対称行列の構築では非零成分の対を列挙します。作業領域は $O(d^2)$ とコールバックの一時配列です。C++17 以降を使用します。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 AtCoder Library（ACL）を使用します。
