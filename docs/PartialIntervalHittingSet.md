---
title: 重み付き区間刺し
documentation_of: //PartialIntervalHittingSet.hpp
library_category: flow/optimization
---

高々指定個数の点で刺せる閉区間の重みの合計を最大化します。全区間を刺すのに必要な最小点数も求められます。

```cpp
#include <bits/stdc++.h>
#include <atcoder/mincostflow>
using namespace std;
using namespace atcoder;
#include "PartialIntervalHittingSet.hpp"

int main() {
    PartialIntervalHittingSet<> intervals;
    intervals.add(1, 3);
    intervals.add(2, 5);
    intervals.add(4, 6, 2);
    assert(intervals.solve(1).value == 3);
    auto best = intervals.solve(2, true);
    assert(best.value == 4 && best.points.size() == 2);
    assert(intervals.min_points_to_cover_all().value == 2);
}
```

登録区間数を $n$、重みの総和を $W$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `PartialIntervalHittingSet<Coord=long long>()` | 空で構築 | $$O(1)$$ |
| `add(l,r,w=1)` | 閉区間と非負の重みを登録 | 償却 $$O(1)$$ |
| `size()` | 登録数を `int` で返す | $$O(1)$$ |
| `solve(k,restore=false)` | 高々 `k` 点で刺せる重みの最大値を計算 | 後述 |
| `min_points_to_cover_all(restore=false)` | 全区間を刺すのに必要な最小点数を右端貪欲法で計算 | $$O(n\log n)$$ |

両方の求解は `Result{long long value, vector<Coord> points}` を返します。`restore=true` では相異なる点を昇順で返し、そうでなければ点列は空です。最大化では `value` は重み、最小化では点数です。最大化は重み 0 の区間を無視し、最小化はそれも対象にします。登録列を保持したまま何度でも求解できます。

`Coord` はソート・比較が可能な型とし、`l <= r`、`w >= 0`、`k >= 0` を満たします。重複・点区間を扱えます。復元点は区間の右端から選ばれます。重み総和は `LLONG_MAX/4` 以下で、フローの費用演算も安全な範囲に収めます。

## 計算量・依存関係

作業領域は $O(n)$ です。全区間を `k` 点以内で刺せる場合は $O(n\log n)$ で終わります。それ以外は [負コスト辺付き最小費用流](Mincostflow_with_Negative.md) を使い、初期 SPFA が通常 $O(n^2)$、増加路計算が $O(Wn\log n)$ の目安です。復元では残余グラフ上で SPFA を追加します。`Mincostflow_with_Negative.hpp` と ACL を使用します。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 AtCoder Library（ACL）を使用します。 使用例は GNU C++17 で実行できます。
