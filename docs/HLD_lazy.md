---
title: Heavy-Light 分解と遅延セグメント木
documentation_of: //HLD_lazy.hpp
library_category: tree/path_query
---

静的な木で、経路・部分木・部分木の外側の集約と一括更新を行います。頂点値と辺値のモードを選べます。

```cpp
#include "HLD_lazy.hpp"
#include <cassert>

struct Sum { long long value; int size; };
Sum op(Sum a, Sum b) { return {a.value + b.value, a.size + b.size}; }
Sum e() { return {0, 0}; }
Sum mapping(long long f, Sum x) { return {x.value + f * x.size, x.size}; }
long long composition(long long f, long long g) { return f + g; }
long long id() { return 0; }
Sum rev(Sum x) { return x; }

int main() {
    HLD_Lazy<Sum, op, e, long long, mapping, composition, id, rev> tree(3);
    tree.add_edge(0, 1);
    tree.add_edge(1, 2);
    tree.build_vertex(0, {{1, 1}, {2, 1}, {3, 1}});
    tree.apply_path(0, 1, 5);
    assert(tree.prod_path(0, 2).value == 16);
    assert(tree.prod_subtree(1).value == 10);
}
```

頂点数を $n$ とし、モノイド・作用の演算と各型のコピーは定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `HLD_Lazy(n)` | 空の木を構築 | $$O(n)$$ |
| `add_edge(u,v)` | 無向辺を追加 | 償却 $$O(1)$$ |
| `build_vertex(root,init)` | 頂点番号順の `vector<S>` で構築 | $$O(n)$$ |
| `build_edge(root,init)` | 辺の追加順の `vector<S>` で構築 | $$O(n)$$ |
| `lca(u,v)` | 最近共通祖先を `int` で返す | $$O(\log n)$$ |
| `prod_path(u,v)`, `apply_path(u,v,f)` | 経路集約を `S` で返す、または作用 `f` を適用 | $$O(\log^2 n)$$ |
| `prod_subtree(u)`, `apply_subtree(u,f)` | 部分木の集約を `S` で返す、または更新 | $$O(\log n)$$ |
| `prod_outside(u)`, `apply_outside(u,f)` | 部分木の外側の集約を `S` で返す、または更新 | $$O(\log n)$$ |

`HLD_Lazy<S,op,e,F,mapping,composition,id,rev_op>` で、`op` は結合演算、`e()` は両側単位元です。`composition(f,g)` は `g` の後に `f`、`id()` は恒等作用です。`mapping` は単位元と結合を保ち、作用の合成と一致させます。`rev_op` は経路を逆に読んだ値を作り、`rev_op(op(a,b)) == op(rev_op(b),rev_op(a))` を満たします。`rev_op(e()) == e()` と `rev_op(rev_op(x)) == x` を満たし、作用と反転の適用順を入れ替えても同じ値になるようにします。非可換の場合は、たとえば順方向・逆方向を対で保持し、それらを交換して反転を実装できます。

頂点は 0 始まりで非空の無向木を渡します。構築用の値列は頂点版で長さ `n`、辺版で長さ `n-1` です。再構築は渡した初期値で状態を置き換えます。頂点モードでは経路の両端を含み、辺モードでは LCA に対応する親辺を除きます。辺モードの部分木は内部辺だけを含み、部分木の外側は根 `u` に入る親辺を含む補集合側（木全体の根の位置は単位元）です。経路は `u` から `v` の順、部分木・外側は分解後の添字順で畳み込みます。空区間は単位元です。

## 計算量・依存関係

保持領域は $O(n)$ です。経路は $O(\log n)$ 区間に分かれます。分解の作業メンバは内部用です。

ヘッダー内部で `<atcoder/lazysegtree>` を読み込みます。 使用例は GNU C++17 で実行できます。
