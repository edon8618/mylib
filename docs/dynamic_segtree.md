---
title: 動的セグメント木
documentation_of: //dynamic_segtree.hpp
library_category: data_structure/range_query
---

座標を事前に登録せず、符号付き 64 bit の半開区間で 1 点更新・区間積・二分探索・区間の初期化を行います。未更新区間の積は既定で単位元となり、座標に応じた初期値も指定できます。

```cpp
#include "dynamic_segtree.hpp"
#include <cassert>
using ll = long long;
ll op(ll a, ll b) { return a + b; }
ll e() { return 0; }
bool ok(ll sum) { return sum <= 5; }

int main() {
    dynamic_segtree<ll, op, e> seg(-(1LL << 60), 1LL << 60);
    seg.reserve(2);
    seg.set(-3, 2);
    seg.multiply(-3, 1);
    seg.set(10, 4);
    assert(seg.get(-3) == 3 && seg.prod(-3, 11) == 7);
    assert(seg.max_right<ok>(-3) == 10);
    assert(seg.min_left(11, [](ll x) { return x <= 5; }) == -2);
    seg.reset(-3, 10);
    assert(seg.all_prod() == 4);
}
```

### 操作

`dynamic_segtree<S, op, e, default_prod = nullptr>` を使います。座標・区間端の型は `long long` です。領域を $[L,R)$、長さを $N=R-L$、$H=1+\lceil\log_2(N+1)\rceil$ とし、値のコピー・移動、モノイド演算、初期値の計算、述語の評価を定数時間とします。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `dynamic_segtree()`, `dynamic_segtree(n)`, `dynamic_segtree(L,R)` | 順に空領域、$$[0,n)$$、$$[L,R)$$ を初期状態で構築 | $$O(1)$$ |
| `dynamic_segtree(v)` | `const std::vector<S>& v` の全要素を 0 始まりで登録 | $$O(N)$$ |
| `reserve(q)` | `std::size_t q` 個の座標を同時に保持できる容量を確保。縮小しない | 拡張時 $$O(q)$$、それ以外 $$O(1)$$ |
| `set(p,x)` | 値を `x` に置換 | 償却 $$O(H)$$ |
| `multiply(p,x)` | 値を `op(get(p),x)` に置換 | 償却 $$O(H)$$ |
| `reset(l,r)` | 半開区間 $$[l,r)$$ を初期状態に戻す | $$O(H)$$ |
| `get(p)` | 位置 `p` の値を `S` で返す | $$O(H)$$ |
| `prod(l,r)` | 半開区間 $$[l,r)$$ の積を `S` で返す | $$O(H)$$ |
| `all_prod()` | 全体の積を `S` で返す | $$O(1)$$ |
| `max_right(l,f)`, `max_right<f>(l)` | `f(prod(l,r))` が真の最大の `r` を `long long` で返す | $$O(H)$$ |
| `min_left(r,f)`, `min_left<f>(r)` | `f(prod(l,r))` が真の最小の `l` を `long long` で返す | $$O(H)$$ |

`op(a,b)` は左から右の順に結合する結合的な演算で、`e()` は両側単位元です。可換性や逆元は不要です。更新と容量確保の返り値は `void` です。問い合わせはすべて `const` で、ノードを生成しません。

`L <= R`、`L <= p < R`、`L <= l <= r <= R` が必要です。空区間の積は `e()` で、空区間の `reset` は何もしません。二分探索では `f(e()) == true` とし、区間を伸ばしたときに真から偽へ単調に変わる、副作用のない述語を使います。全域で真なら `max_right` は `R`、`min_left` は `L` を返します。テンプレート形式の述語は `bool f(S)` です。添字の範囲と `f(e())` は `assert` で検査します。

### 未更新区間の初期値

`default_prod(l,r)` には初期配列の区間積を返す関数を指定します。任意の $l \le m \le r$ で `default_prod(l,r) == op(default_prod(l,m),default_prod(m,r))` を満たし、空区間の積は `e()` とします。実装は空区間でこの関数を呼びません。初期値は構築後に変えないでください。

次は全要素を 1 で初期化する例です。未更新区間の途中でも二分探索が止まります。

```cpp
#include "dynamic_segtree.hpp"
#include <cassert>
using ll = long long;
ll op(ll a, ll b) { return a + b; }
ll e() { return 0; }
ll ones(ll l, ll r) { return r - l; }

int main() {
    dynamic_segtree<ll, op, e, ones> seg(1LL << 60);
    assert(seg.max_right(10, [](ll x) { return x <= 7; }) == 17);
    seg.multiply(15, 99);
    assert(seg.prod(10, 20) == 109);
    seg.reset(15, 16);
    assert(seg.prod(10, 20) == 10);
}
```

`reset` 後の区間積は `default_prod(l,r)`（省略時は `e()`）となります。`vector` から構築した場合も同様で、元の配列の値は保存しません。領域の長さが `long long` に収まらない場合は、初期値や演算のオーバーフローに注意してください。

### 計算量・依存関係

同時に登録された座標数の最大値を $Q$ とします。`vector` の各要素や初期値と等しい値を明示的に書いた座標も登録に含め、`reset` で登録を解除します。分岐のない経路を圧縮するため、$Q>0$ なら最大 $2Q-1$ ノードです。切り離した部分木の領域は後の更新で再利用します。`reset` で確保済み容量は縮小しません。

`S = long long` の場合、`reserve(q)` は根を除き $64\max(0,q-1)$ バイト以上の領域を確保します。引数は同時に保持する座標数です。すべての更新回数を指定すると、同じ座標を何度も更新する場合に必要以上の容量を確保することがあります。

空間は予約を含めて $O(1+\max(Q,q))$、再帰の作業領域は $O(H)$ です。ノード番号に `int` を使うため $Q,q \le 2^{30}$ とします（32 bit の `int` の場合）。容量拡張を伴う更新は最悪 $O(H+Q)$ で、十分な `reserve` 後は最悪 $O(H)$ です。

C++17 以降の GCC / Clang 向けです。`__builtin_clzll` を使います。ACL への依存はありません。
