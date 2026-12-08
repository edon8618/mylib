---
title: Aho–Corasick
documentation_of: //AhoCorasick.hpp
library_category: string/matching
---

複数パターンを登録し、検索中の各位置で終わるパターンを取得します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "AhoCorasick.hpp"
int main(){
    AhoCorasick<> ac;
    ac.insert("a", 0); ac.insert("ba", 1); ac.build();
    long long state = 0, ans = 0;
    for(char c : string("aba")){
        state = ac.step(state, c);
        ans += ac.count_matches(state);
    }
    assert(ans == 3);
    cout << ans << '\n';
}
```

アルファベットの大きさを $C$、状態数を $V$、登録文字列の長さを $m$、全受理 ID 列の合計長を $A$ とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `AhoCorasick()` | 根（状態 0）を作る | $$O(C)$$ |
| `insert(s,word_id)` | `string` と `int` の ID を登録 | 償却 $$O(mC)$$ |
| `build()` | 失敗辺・遷移・受理 ID を構築 | $$O(VC+A)$$ |
| `step(state,c)` | 次の状態番号を `int` で返す | $$O(1)$$ |
| `count_matches(state)` | その位置で終わる登録数を `int` で返す | $$O(1)$$ |
| `nodes[state].accept` | 受理 ID の `vector<int>`。登録の重複を保持 | 参照 $$O(1)$$、列挙は出力長に比例 |

`AhoCorasick<char_size=26, base='a'>` を使い、全入力文字が `0 <= c - base < char_size` を満たすようにします。非空のパターンを登録し終えてから一度だけ `build()` を呼びます。構築前は Trie としても使えます。この場合、遷移がなければ `step` は `-1` を返し、受理 ID は状態に直接登録されたものだけです。

## 計算量・依存関係

保持領域は $O(VC+A)$ です。$A$ は状態数と登録件数の積まで増えます。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
