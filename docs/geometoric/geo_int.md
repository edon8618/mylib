---
title: 整数座標の幾何
documentation_of: //geometoric/geo_int.hpp
library_category: integer_geometry/basic
---

整数座標で点・線分・凸包・包含判定・直径・Minkowski 和・最近点対を扱います。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "geometoric/geo_int.hpp"
int main(){
    using geo_int::P;
    vector<P> a = {{0,0},{2,0},{2,2},{0,2},{1,1}};
    auto h = geo_int::convexHull(a);
    assert(geo_int::area2(h) == 8 && geo_int::diameter2(h) == 8);
    assert(geo_int::pointInConvex(h,{1,1}) == 2);
    cout << geo_int::toString(geo_int::area2(h)) << '\n';
}
```

多角形または点列の長さを $n$、第 2 の入力の長さを $m$ とします。名前空間は `geo_int` です。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `P()`, `P{x,y}`, `a+b`, `a-b`, `-a`, `a*k`, `k*a`, `a==b`, `a!=b`, `a<b`, `in >> a`, `out << a` | 点の構築、ベクトル演算・整数倍、比較（座標辞書順）・入出力 | $$O(1)$$ |
| `dot(a,b)`, `cross(a,b)`, `cross(a,b,c)`, `norm2(a)`, `dist2(a,b)` | 内積、外積、二乗ノルム・二乗距離を `i128` で返す | $$O(1)$$ |
| `orient(a,b,c)`, `sgn(x)` | 向きまたは符号を `-1/0/1` で返す。反時計回りが正 | $$O(1)$$ |
| `onSegment(a,b,p)`, `segmentsIntersect(a,b,c,d)` | 閉線分上か、端点接触を含めて閉線分が交わるかを判定 | $$O(1)$$ |
| `convexHull(pts,keepCollinear=false)` | 反時計回りの凸包を `Poly` で返す | $$O(n\log n)$$ |
| `area2(poly)`, `perimeter(poly)` | 符号付き面積の 2 倍を `i128`、周長を `long double` で返す | $$O(n)$$ |
| `pointInPolygon(poly,p)` | 点の位置を外 0、境界 1、内 2 で返す | $$O(n)$$ |
| `pointInConvex(h,p)` | 凸多角形で同じ包含判定 | $$O(\log n)$$ |
| `diameter2(h)` | 凸多角形の直径の二乗を `i128` で返す | $$O(n)$$ |
| `minkowskiSum(a,b)` | 凸多角形の Minkowski 和を `Poly` で返す | $$O(n+m)$$ |
| `closestPair2(pts)` | 最近点対の二乗距離を `optional<i128>` で返す | $$O(n\log n)$$ |
| `abs128(x)`, `gcd128(a,b)`, `toString(x)` | 絶対値、最大公約数、10 進文字列 | 順に定数、互除法、桁数に比例 |

座標は `long long` で、`Poly` は `vector<P>`、`i128` は `__int128_t` です。凸包含・直径・Minkowski 和には冗長な一直線上の点を除いた反時計回りの凸包を渡します。`convexHull` は重複を除き、全点が一直線なら既定で両端のみを返します。`keepCollinear=true` では境界上の点を残します。直径は 2 点未満で 0、Minkowski 和は一方が空なら空、最近点対は 2 点未満で `nullopt` です。2 頂点の周長は線分長の 2 倍です。

座標の差・和を `long long`、積や総面積を `i128` に収めます。最近点対の二乗距離は $2^{125}$ 未満とし、走査で評価する差・二乗も型内に収めます。`abs128` および `gcd128` の引数には最小の `i128` を渡さないでください。

## 計算量・依存関係

作業・出力領域は入力サイズに対して線形です。GNU の `__int128_t` を使用します。`tmp.cpp` の `ll/ld` マクロを使う場合はその定義前に読み込みます。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
