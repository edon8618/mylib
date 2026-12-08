---
title: Heavy-Light 分解による木 DP
documentation_of: //HLD_DP.hpp
library_category: tree/dp
---

重い子からの遷移を関数で表し、Heavy Path 上の関数を分割統治で合成します。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "HLD_DP.hpp"
struct Func { long long b; }; // f(x)=x+b
int main(){
    HLD hld(3);
    hld.add_edge(0,1); hld.add_edge(1,2); hld.build();
    auto ml = [](int,vector<long long>& ss){
        long long b = 1;
        for(long long x : ss) b += x;
        return Func{b};
    };
    auto mp = [](Func f,Func g){ return Func{f.b+g.b}; };
    auto ev = [](Func f){ return f.b; }; // f(0)
    HeavyLightDP<long long,Func> dp(hld,ml,mp,ev);
    assert(dp.solve() == 3);
    cout << dp.solve() << '\n';
}
```

頂点数を $n$ とし、コールバック・型のコピーや移動が定数時間の場合を示します。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `HLD(n)` | 隣接リストと分解用領域を初期化 | $$O(n)$$ |
| `add_edge(u,v)` | 無向辺を追加 | 償却 $$O(1)$$ |
| `build(root=0)` | 木を Heavy-Light 分解 | $$O(n)$$ |
| `HeavyLightDP<Data,Func>(hld,ml,mp,ev)` | 分解済みの `HLD` を参照し、3 つの関数を保持 | $$O(1)$$ |
| `solve(root=0)` | 指定の根における木全体の DP を `Data` で返す | $$O(n)$$ |

非空の無向木を 0 始まりで作り、`build` を一度呼びます。`solve` の根は構築時と同じにします。`hld` を DP より長く生存させます。`Data` と `Func` は既定構築・移動・代入が可能な型を使います。

`ml(int v,vector<Data>& dp)` は light な子の結果から `v` の遷移 `Func` を作ります。`mp(Func f,Func g)` は上側の `f` と下側の `g` を `f(g(x))` の順で結合します。`ev(Func)` はパス全体の遷移を評価して `Data` を返します。合成は結合的に定義します。`in/out/rev/head/parent/heavy_child/sz` は分解結果として参照できます。

## 計算量・依存関係

各頂点の `ml` は 1 回、`ev` は各パス 1 回で、合成回数は合計 $O(n)$ です。保持・作業領域は値の個数で $O(n)$ で、DFS は最悪 $O(n)$ の深さです。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
