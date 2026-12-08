---
title: 浮動小数点幾何・円
documentation_of: //geometoric/geo_real.hpp
library_category: geometry/basic
---

実数座標で直線・線分・凸多角形・円の交差や接線を求めます。

```cpp
#include <bits/stdc++.h>
using namespace std;
#include "geometoric/geo_real.hpp"
int main(){
    using geo_real::P;
    auto h = geo_real::convexHull(vector<P>{{0,0},{2,0},{2,2},{0,2}});
    assert(geo_real::eq(geo_real::area(h),4));
    auto p = geo_real::lineIntersection({{0,0},{2,2}},{{0,2},{2,0}});
    assert(p && geo_real::samePoint(*p,{1,1}));
    cout << fixed << setprecision(10) << geo_real::area(h) << '\n';
}
```

入力の点数を $n$、第 2 の多角形の点数を $m$ とします。名前空間は `geo_real` です。

| 操作 | 内容・返り値 | 計算量 |
| --- | --- | --- |
| `P()`, `P{x,y}`, `a+b`, `a-b`, `-a`, `a*k`, `k*a`, `a/k`, `a==b`, `a<b`, `in >> a`, `out << a` | 点の構築、ベクトル演算、実数倍・除算、比較、入出力 | $$O(1)$$ |
| `sgn(x)`, `eq(a,b)`, `samePoint(a,b)` | 符号、実数または点の近似一致 | $$O(1)$$ |
| `dot(a,b)`, `cross(a,b)`, `cross(a,b,c)`, `norm2(a)`, `len(a)`, `dist(a,b)`, `orient(a,b,c)` | 内積、外積、二乗ノルム、長さ、距離、向き | $$O(1)$$ |
| `rotate90(p)`, `rotate(p,theta)` | 反時計回りの回転を `P` で返す | $$O(1)$$ |
| `projection(l,p)`, `reflection(l,p)` | 直線への射影・直線対称点を `P` で返す | $$O(1)$$ |
| `lineIntersection(l,m)` | 一意な交点を `optional<P>` で返す。平行・一致は `nullopt` | $$O(1)$$ |
| `onSegment(a,b,p)`, `segmentsIntersect(s,t)` | 閉線分上の点か、または閉線分が交わるかを `bool` で判定 | $$O(1)$$ |
| `distance(Line,P)`, `distance(Segment,P)`, `distance(Segment,Segment)` | 距離を `long double` で返す | $$O(1)$$ |
| `convexHull(pts)` | 反時計回りの凸包を `Poly` で返す。冗長な一直線上の点を省く | $$O(n\log n)$$ |
| `signedArea(poly)`, `area(poly)` | 符号付き・非負の面積を `long double` で返す | $$O(n)$$ |
| `pointInPolygon(poly,p)` | 外・境界・内を `0/1/2` で返す | $$O(n)$$ |
| `pointInConvex(h,p)` | 凸多角形で同じ包含判定 | $$O(\log n)$$ |
| `convexCut(poly,l)` | 有向直線の左側（境界込み）に切って `Poly` を返す | $$O(n)$$ |
| `convexIntersection(a,b)` | 凸多角形の共通部分を `Poly` で返す | $$O(m(n+m))$$ |
| `circle2(a,b)`, `circle3(a,b,c)` | 直径円または外接円を `Circle` で返す | $$O(1)$$ |
| `contains(c,p)` | 円内または円周上かを `bool` で返す | $$O(1)$$ |
| `minimumEnclosingCircle(pts)` | 最小包含円を `Circle` で返す | 最悪 $$O(n^3)$$ |
| `circleLineIntersection(c,l)`, `circleCircleIntersection(a,b)`, `tangentPoints(c,p)` | 0～2 個の交点または接点を `vector<P>` で返す | $$O(1)$$ |
| `commonTangents(a,b)` | 共通接線を `vector<Line>` で返す | $$O(1)$$ |
| `circlePolygonIntersectionArea(poly,c)` | 単純多角形と円の共通面積を `long double` で返す | $$O(n)$$ |

座標、距離、半径は `long double` で、角度はラジアンです。`EPS=1e-12L` を使い、円周率は `PI` で参照できます。`P` の等値と辞書順比較は誤差を使わないので、近似一致には `samePoint` を使います。`Line{a,b}` は異なる 2 点、`Segment{a,b}` は閉線分、`Circle{c,r}` は中心・非負の半径、`Poly` は `vector<P>` です。点の除算には非零の除数を指定します。凸演算には反時計回りの凸多角形を使い、共通部分の計算では双方 3 頂点以上の非退化な多角形を渡します。符号付き面積は反時計回りが正です。

3 点が一直線と判定される場合の `circle3` は最遠点対の直径円、空入力での包含円は原点を中心とする半径 0 の円です。一致円の無限個の交点・接線は空配列です。接する円の共通接線では `Line.b` が接線方向を指定する点として使われます。

## 計算量・依存関係

作業・出力領域は $O(n+m)$ です。包含円は固定 seed で入力を並べ替えます。一様な順序を仮定した期待線形時間とは区別してください。`tmp.cpp` の `ll/ld` マクロを使う場合には定義前に読み込みます。

標準ライブラリを使用します。 使用例は GNU C++17 で実行できます。
