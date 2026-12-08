---
title: Implicit Treap
documentation_of: //implicit_treap.hpp
library_category: data_structure/dynamic_sequence
---

挿入・削除できる列で、半開区間の集約、一括更新、反転を扱います。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "implicit_treap.hpp"
struct S { long long sum,len; };
using F = long long;
S op(S a,S b){ return {a.sum+b.sum,a.len+b.len}; }
S e(){ return {0,0}; }
S mapping(F f,S x){ return {x.sum+f*x.len,x.len}; }
F composition(F f,F g){ return f+g; }
F id(){ return 0; }
S rev_op(S x){ return x; }
int main(){
    implicit_treap<S,F,op,e,mapping,composition,id,rev_op> seq;
    seq.build(vector<S>{{1,1},{2,1},{3,1}});
    seq.range_reverse(0,3); seq.apply(0,2,10);
    seq.insert(1,{5,1}); seq.erase(3);
    assert(seq.get(0).sum == 13 && seq.prod(0,3).sum == 30);
    cout << seq.prod(0,3).sum << '\n';
}
```

現在の列長を $n$、構築入力の長さを $m$ とします。値と作用の演算・コピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `implicit_treap()` | 空列を作る | $$O(1)$$ |
| `size()` | 要素数を `int` で返す | $$O(1)$$ |
| `build(v)` | 配列 `vector<S>` で列全体を置き換える | 期待 $$O(n+m\log m)$$ |
| `get(i)` | 位置 `i` の値を `S` で返す。範囲外は `e()` | 期待 $$O(\log n)$$ |
| `insert(pos,x)` | 位置 `pos` の直前へ追加。`pos==size()` は末尾 | 期待 $$O(\log n)$$ |
| `erase(pos)` | 位置 `pos` を削除。`pos==size()` は無操作 | 期待 $$O(\log n)$$ |
| `apply(l,r,f)`, `range_reverse(l,r)` | 作用の一括適用、または区間の反転 | 期待 $$O(\log n)$$ |
| `prod(l,r)` | 区間を左から右へ集約し `S` で返す | 期待 $$O(\log n)$$ |
| `to_vector()` | 現在の順序で `vector<S>` に展開 | $$O(n)$$ |

`implicit_treap<S,F,op,e,mapping,composition,id,rev_op>` を使います。`op` は結合的で `e()` は両側単位元です。`mapping` は単位元と結合を保ち、`composition(f,g)` は `g` の後に `f`、`id()` は恒等作用です。`rev_op` は逆順の表現を作り、結合の引数順を反転し、二度適用すると元に戻るものを使います。反転と更新を整合させます。`rev_op` と `mapping` は単一要素にも適用されます。

添字は 0 始まりです。区間は `0 <= l <= r <= size()`、空区間の集約は `e()` です。構築した列は move できます。ノードと構築補助関数は内部用です。

## 計算量・依存関係

保持領域は $O(n)$ です。期待時間は乱択で得られる木の高さに基づきます。1 回の位置・区間操作と再帰深さは最悪 $O(n)$ です。

使用例の標準ヘッダーと名前空間宣言を対象ヘッダーの前に置きます。 使用例は GNU C++17 で実行できます。
