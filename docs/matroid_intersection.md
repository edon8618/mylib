---
title: マトロイド共通独立集合
documentation_of: //matroid_intersection.hpp
library_category: graph/optimization
---

同じ台集合上の 2 つのマトロイドについて、共通独立集合の最大サイズや最大重みを求め、選択要素を復元します。

```cpp
#include "matroid_intersection.hpp"
#include <cassert>

struct Partition {
    std::vector<int> group;
    std::vector<int> count;
    void build(const std::vector<char>& selected) {
        count.assign(2, 0);
        for (int i = 0; i < int(group.size()); ++i)
            if (selected[i]) ++count[group[i]];
    }
    bool can_add(int x) const { return count[group[x]] == 0; }
    bool can_exchange(int x, int y) const {
        return group[x] == group[y] || can_add(x);
    }
};

int main() {
    Partition left{{0, 0, 1}, {}}, right{{0, 1, 0}, {}};
    auto largest = matroid_intersection(3, left, right);
    assert((largest == std::vector<int>{1, 2}));
    auto heaviest = matroid_intersection_max_weight(
        std::vector<int>{10, 2, 3}, left, right);
    assert((heaviest == std::vector<int>{0}));
}
```

要素数 $n$、最大共通独立集合サイズ $r$ とし、両マトロイドを合わせた 1 回の構築・追加判定・交換判定の費用をそれぞれ $B,A,X$ とします。重み演算は定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `matroid_intersection_max_cardinality(n,m1,m2)`, `matroid_intersection(n,m1,m2)` | 要素数最大の共通独立集合 | $$O((r+1)(B+n+nA+nr(X+1)))$$ |
| `matroid_intersection_max_weight(w,m1,m2)` | 重み和最大の共通独立集合。空集合も候補 | $$O((r+1)(B+nA+nr(X+\log(n+1))+n^2))$$ |
| `matroid_intersection_max_cardinality_weight(w,m1,m2)` | 要素数を最大化し、その中で重み和を最大化 | $$O((r+1)(B+nA+nr(X+\log(n+1))+n^2))$$ |

全操作は選択した 0 始まりの添字を昇順の `vector<int>` で返します。要素数 `n` は非負で、重み付きでは `vector<T> w` の長さが要素数です。負・零の重みも使えます。64 bit 以下の整数は整数演算で、有限の浮動小数点重みは内部で `long double` を使うため丸め誤差の影響を受けます。

`m1,m2` は非 const 参照で、各反復で `build(const vector<char>& selected)` を呼びます。選択済みの要素を 1 で示し、与えられる集合は両方で独立です。`can_add(int x)` は未選択要素の追加、`can_exchange(int x,int y)` は選択済み `y` を未選択 `x` に置き換えた場合の独立性を `bool` で返します。オラクルは選択配列を書き換えず、構築した集合に対して応答します。

## 計算量・依存関係

オラクルを除く追加領域は $O(n)$ です。C++17 以降と GCC/Clang の `__int128_t` を使用します。

標準ライブラリを使用します。
