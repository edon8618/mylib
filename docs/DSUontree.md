---
title: DSU on Tree
documentation_of: //DSUontree.hpp
library_category: tree/subtree_query
---

部分木ごとの処理を、頂点の追加・除去で状態を使い回しながら実行します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "DSUontree.hpp"
int main(){
    vector<long long> value = {1,2,3}, ans(3);
    long long sum = 0;
    auto add = [&](int v){ sum += value[v]; };
    auto del = [&](int v){ sum -= value[v]; };
    auto query = [&](int v){ ans[v] = sum; };
    DSUonTree dsu(3,add,del,query);
    dsu.add_edge(0,1); dsu.add_edge(0,2); dsu.build();
    assert((ans == vector<long long>{6,2,3}));
    cout << ans[0] << '\n';
}
```

頂点数を $n$、各コールバックを定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `DSUonTree(n,add,del,query)` | 頂点数と 3 つのコールバックを指定 | $$O(n)$$ |
| `add_edge(u,v)` | 無向辺を追加 | $$O(1)$$ |
| `build(root=0)` | 各頂点で、その部分木だけを状態に含めて `query(v)` を実行 | $$O(n\log n)$$ |

テンプレート引数 `Add,Del,Query` は構築時に推論できます。各関数は `int v` を受け取り、返り値は使用しません。`add(v)` と `del(v)` は逆操作とし、開始時の状態は空にします。非空の無向木を 0 始まりの番号で作り、全辺追加後に一度だけ `build` します。処理後は木全体が状態に残ります。

## 計算量・依存関係

追加・除去は合計 $O(n\log n)$ 回、問い合わせは $n$ 回です。保持領域は $O(n)$、再帰深さは最悪 $O(n)$ です。構築配列・DFS は内部用です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
