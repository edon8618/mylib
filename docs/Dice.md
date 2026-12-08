---
title: サイコロの回転
documentation_of: //Dice.hpp
library_category: misc/simulation
---

6 面の値を保持し、転がす操作と回転後の向きの列挙を行います。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "Dice.hpp"
int main(){
    Dice<long long> d(array<long long,6>{1,2,3,4,5,6});
    d.roll_N();
    assert(d.top() == 2 && d.get_all_rotations().size() == 24);
    cout << d.bottom() << '\n'; // 5
}
```

面の値の代入・コピー・比較を定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `Dice()`, `Dice(const array<T,6>& v)` | 全て 0 または指定した面の値で構築 | $$O(1)$$ |
| `top()`, `bottom()` | 上面・下面を `T` で返す | $$O(1)$$ |
| `roll_N()`, `roll_S()`, `roll_E()`, `roll_W()` | 順に前、後、左、右の面が上へ来るように転がす | $$O(1)$$ |
| `roll_R()`, `roll_L()` | 上下を固定し、前の面を順に左、右へ回す | $$O(1)$$ |
| `get_all_rotations()` | 24 方向を `vector<Dice<T>>` で返す | $$O(1)$$ |
| `a == b`, `a != b`, `a < b` | 現在の面配列を比較し `bool` を返す | $$O(1)$$ |

`Dice<T=int>` の公開配列 `val` は上・前・右・左・後・下の順です。同じ値の面があると、列挙結果に同じ配列が現れます。

## 計算量・依存関係

保持領域・出力領域ともに $O(1)$ です。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
