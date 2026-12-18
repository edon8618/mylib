#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/extend_gcd.md
//https://atcoder.jp/contests/abc371/submissions/72833170
// 引数の型はすべて<T>でそろえる
// a*x + b*y == d
template<typename T>
T extend_gcd(T a, T b, T &x, T &y) {
    if (b == 0) {
        x = 1; y = 0;
        return a;
    }
    T x1, y1;
    T d = extend_gcd(b, T(a % b), x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return d;
}