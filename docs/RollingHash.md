---
title: Rolling Hash
documentation_of: //RollingHash.hpp
library_category: string/substring
---

文字列や整数列の区間ハッシュを取得し、区間の比較や結合を行います。法は $2^{61}-1$ で、基数と要素変換用の seed は実行ごとに乱択します。任意型の列も変換関数を指定すれば扱えます。

```cpp
#include "RollingHash.hpp"
#include <cassert>

int main() {
    RollingHash rh("abcabc");
    assert(rh.get(0, 3) == rh.get(3, 6));
    assert(rh.concat(0, 3, 3, 6) == rh.get(0, 6));
}
```

列の長さを $n$ とし、要素の変換は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `RollingHash(s)` | `std::string` または 64 bit 以下の整数型の `std::vector<T>` から構築 | 償却 $$O(n)$$ |
| `RollingHash(a,encode)` | `std::vector<T>` の各要素を `encode` で整数化して構築 | 償却 $$O(n)$$ |
| `get(l,r)` | 半開区間 $$[l,r)$$ のハッシュを `uint64_t` で返す | $$O(1)$$ |
| `RollingHash::concat(h1,h2,len2)` | `h1` と `h2` に対応する列をこの順に結合したハッシュを `uint64_t` で返す。`len2` は後半の列の長さ | $$O(1)$$ |
| `concat(l1,r1,l2,r2)` | 同一インスタンスの 2 区間をこの順に結合したハッシュを `uint64_t` で返す | $$O(1)$$ |
| `RollingHash::init_base()` | 基数と seed を初期化する。構築時に自動で呼び出され、初期化済みなら何もしない | 列長に対して $$O(1)$$ |

添字は 0 始まりです。すべての区間は `0 <= l <= r <= n` を満たす半開区間とし、列長は `INT_MAX` 以下とします。空列・空区間も扱え、空区間のハッシュは `0` です。`get` と 4 引数の `concat` は `const` メンバ関数です。

### 整数列・任意型の列

`RollingHash(a)` は 64 bit 以下の整数型の `std::vector<T>` に対応します。負数や `vector<bool>` も使用できます。通常の整数は `uint64_t` に変換し、`char` と `std::string` の各文字は `unsigned char` として扱います。

`pair` や自作構造体などを扱う場合は `RollingHash(a,encode)` を使います。`encode` は要素を 1 個受け取り、`uint64_t` に変換できる整数を返す関数です。同じ要素には同じ値を返し、異なる要素はできる限り異なる値に変換してください。変換結果は `uint64_t` の全域を使えます。

```cpp
#include "RollingHash.hpp"
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

int main() {
    std::vector<long long> a = {-5, 2, -5, 2};
    RollingHash ra(a);
    assert(ra.get(0, 2) == ra.get(2, 4));

    std::vector<std::pair<std::int32_t, std::int32_t>> p = {{1,-2}, {3,4}, {1,-2}};
    RollingHash rp(p, [](const auto& x) -> std::uint64_t {
        return (std::uint64_t(std::uint32_t(x.first)) << 32) | std::uint32_t(x.second);
    });
    assert(rp.get(0, 1) == rp.get(2, 3));
}
```

### ハッシュの結合

`concat(l1,r1,l2,r2)` は、同一インスタンスの $[l_1,r_1)$ と $[l_2,r_2)$ をこの順で結合します。区間は重複していても、元の列の添字順と逆でも構いません。空区間も指定できます。

異なるインスタンスの区間や、既に結合したハッシュをさらに結合する場合は、3 引数の `RollingHash::concat(h1,h2,len2)` を使います。

```cpp
#include "RollingHash.hpp"
#include <cassert>

int main() {
    RollingHash s("abcdef"), t("uvwxyz");
    RollingHash abef("abef"), abwx("abwx"), abwxyz("abwxyz");

    assert(s.concat(0, 2, 4, 6) == abef.get(0, 4));

    auto h = RollingHash::concat(s.get(0, 2), t.get(2, 4), 2);
    assert(h == abwx.get(0, 4));

    h = RollingHash::concat(h, t.get(4, 6), 2);
    assert(h == abwxyz.get(0, 6));
}
```

3 引数版の `h1`、`h2` は `0 <= h < MOD` を満たし、`len2` は `h2` が表す列の正しい長さを指定します。`len2` は 0 以上で、これまでに構築した最大の列長以下である必要があります。後半に長い結合済みの列を指定する場合は、必要な長さ以上の列を先に構築して共有の累乗表を確保してください。4 引数版では、有効な区間を指定すれば追加の準備は不要です。

### 注意点

ハッシュ衝突の可能性があるため、等値判定では列の長さも確認してください。`encode` 自体が衝突した場合、内部の乱択では解消できません。敵対入力に対する厳密な衝突確率や衝突しないことは保証しません。

基数・seed・累乗表は全インスタンスで共有されるため、同じ実行中で同じ整数表現を使用した列はインスタンスをまたいで比較できます。異なる実行で得たハッシュ値を比較することはできません。公開メンバ `MOD`、`base`、`power`、`hash` のうち変更可能なものを直接書き換えないでください。共有状態の初期化・拡張を伴う並行構築には対応しません。

### 計算量・依存関係

列の長さを $n$、これまでに構築した最大の列長を $n_{\max}$、要素 $i$ の変換に要する時間を $C_i$ とします。構築は共有の累乗表の拡張を含めて償却 $O(n+\displaystyle\sum_{i=0}^{n-1} C_i)$、要素変換が定数時間なら償却 $O(n)$ です。`get` と両方の `concat` は $O(1)$ です。

各インスタンスの保持領域は $O(n)$、全インスタンスで共有する累乗表は $O(n_{\max})$ です。空列でも定数領域を使用します。

C++17 以降と GCC/Clang の `__uint128_t` 拡張を使用します。必要な標準ヘッダーは内部で include しており、ACL や他の自作ヘッダーへの依存はありません。
