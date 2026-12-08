---
title: 遅延作用付き Link-Cut Tree
documentation_of: //LazyLinkCutTree.hpp
library_category: tree/dynamic_tree
---

動的な森で、辺の追加・削除と経路の集約・位置検索を行います。頂点値に加えて辺には通過方向ごとの値を持たせられます。経路への遅延作用も扱います。

```cpp
#include "LazyLinkCutTree.hpp"
#include <cassert>

struct Sum { long long value; int size; };
Sum op(Sum a, Sum b) { return {a.value + b.value, a.size + b.size}; }
Sum e() { return {0, 0}; }
Sum mapping(long long f, Sum x) { return {x.value + f * x.size, x.size}; }
long long composition(long long f, long long g) { return f + g; }
long long id() { return 0; }

int main() {
    LazyLinkCutTree<Sum, op, e, long long, mapping, composition, id> tree(2);
    tree.set(0, {1, 1});
    tree.set(1, {2, 1});
    tree.link_edge(0, 1, {3, 1}, {5, 1});
    tree.apply(0, 1, 10);
    assert(tree.prod(0, 1).value == 36);
    assert(tree.prod(1, 0).value == 38);
}
```

頂点数を $n$、これまでに成功した辺追加数を $a$ とします。値・作用の演算とコピーは定数時間とし、ハッシュ操作は期待定数時間です。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `LazyLinkCutTree(n)` | 孤立頂点を作り、値を `e()` で初期化 | $$O(n)$$ |
| `link(u,v)` | 両方向の値が `e()` の辺を追加。同成分なら無操作 | 償却 $$O(\log n)$$ |
| `link_edge(u,v,f,g)` | 異なる成分間に `u→v` の値 `f`、逆向きの値 `g` の辺を追加し ID を `int` で返す | 償却 $$O(\log n)$$ |
| `cut(u,v)`, `cut_edge(id)` | 直接結ぶ辺、または有効な ID の辺を削除。端点指定で辺がなければ無操作 | 償却 $$O(\log n)$$ |
| `get_edge_id(u,v)` | 直接結ぶ辺の ID を `int` で返す。不在時は `-1` | 期待 $$O(1)$$ |
| `is_connected(u,v)`, `find_root(v)` | 連結かを `bool`、現在の根を頂点番号 `int` で返す | 償却 $$O(\log n)$$ |
| `set(v,x)`, `get(v)` | 頂点値を上書き、または `S` で取得 | 償却 $$O(\log n)$$ |
| `set_edge(id,x)`, `set_edge(id,f,g)`, `set_edge(u,v,f,g)` | 両方向同じ値、追加時の順、または指定端点の順で辺値を更新 | 償却 $$O(\log n)$$ |
| `get_edge(id)`, `get_edge(u,v)` | 追加時の順、または指定端点の順で辺の両方向の値を `pair<S,S>` で返す | 償却 $$O(\log n)$$ |
| `prod(u,v)` | 両端を含め、頂点と辺を通過順に集約した `S` | 償却 $$O(\log n)$$ |
| `try_prod(u,v)` | 同じ集約を `optional<S>` で返す。非連結は `nullopt` | 償却 $$O(\log n)$$ |
| `vertex_count(u,v)`, `edge_count(u,v)` | 経路上の頂点数、辺数を `int` で返す | 償却 $$O(\log n)$$ |
| `kth_vertex(u,v,k)`, `kth_edge(u,v,k)` | `u` 側から 0 始まりで指定した頂点番号、辺 ID を `int` で返す | 償却 $$O(\log n)$$ |
| `split(u,v)` | 経路を露出して `v` をその補助木の根にする | 償却 $$O(\log n)$$ |
| `get_prod(v)`, `get_sz(v)` | 直前の `split` の経路集約 `S`、頂点数 `int` | $$O(1)$$ |
| `get_kth(v,k)` | 直前の `split` の経路で 0 始まりの第 `k` 頂点を取得 | 償却 $$O(\log n)$$ |
| `apply(u,v,f)` | 両端の頂点値と経路上の辺の両方向の値に作用を適用 | 償却 $$O(\log n)$$ |

`LazyLinkCutTree<S,op,e,F,mapping,composition,id>` の `op` は通過順に適用する結合演算で、`e()` は両側単位元です。非可換演算を使えます。頂点値は両方向で共通です。辺値の基準方向は追加時に固定されます。頂点のみを集約する場合は `link` を使い、辺のみを集約する場合は頂点の値を `e()` にします。

頂点番号は 0 始まりで、辺 ID は成功した追加ごとに 0 から増えます。削除済み ID は再利用されません。ID 指定の操作では生存する辺を渡し、端点指定で値を操作する場合は直接結ぶ辺が必要です。`set_edge` の 3 引数形式は ID による指定です。同じ値を端点で指定する場合は `set_edge(u,v,x,x)` と書きます。`try_prod` 以外の経路操作は連結が前提です。順位は各個数未満とします。

根は経路操作や切断などで変わります。低水準の `get_prod/get_sz/get_kth` は `split(u,v)` の直後に使います。`get_kth` や値の取得・変更などで補助木が変わった場合、必要に応じて再度 `split` します。

作用 `F` はコピー・代入できる型です。`mapping(f,x)` は値にも集約にも適用され、`mapping(f,e()) == e()` と `mapping(f,op(x,y)) == op(mapping(f,x),mapping(f,y))` を満たします。`composition(f,g)` は `g` の後に `f` を作用させ、`id()` を単位元とします。`mapping(id(),x) == x` および `mapping(composition(f,g),x) == mapping(f,mapping(g,x))` が必要です。同じ作用が進行方向によらず順逆両方の辺値にかかります。

## 計算量・依存関係

保持領域は $O(n+a)$ です。1 回の Splay 操作は最悪 $O(n)$ で、ハッシュの検索・更新も衝突時には線形になることがあります。C++17 以降を使用します。

標準ライブラリを使用します。
