#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/dynamic_segtree.md
#include <cassert>
#include <cstddef>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

// Sparse segment tree. Suppress unary paths and fill gaps with default_prod.
template<class S, auto op, auto e, auto default_prod = nullptr>
class dynamic_segtree {
    using I = long long;
    using U = unsigned long long;
    static constexpr bool custom = !std::is_same_v<decltype(default_prod), std::nullptr_t>;

    static S initial(I l, I r) {
        if constexpr (custom) {
            if (l < r) return default_prod(l, r);
        }
        return e();
    }

    // Each node covers [lo,hi) from its first to its last stored point.
    // The highest differing bit separates the two children, even across zero.
    struct Node {
        I lo, hi;
        S sum;
        int left = -1, right = -1;
    };
    I low = 0, high = 0;
    int root = -1, unused = -1;
    std::vector<Node> nodes;

    static U top_bit(U x) {
        return x ? (1ULL << (63 - __builtin_clzll(x))) : 0;
    }

    // Leave detached subtrees intact. Unpack only one node per allocation.
    void recycle(int i) {
        if (i < 0) return;
        // A detached root no longer needs its lower bound. Use it as the free-list link.
        nodes[i].lo = unused;
        unused = i;
    }

    int make(Node x) {
        if (unused < 0) {
            assert(nodes.size() < std::size_t(std::numeric_limits<int>::max()));
            nodes.push_back(std::move(x));
            return int(nodes.size()) - 1;
        }
        int i = unused;
        unused = int(nodes[i].lo);
        recycle(nodes[i].left);
        recycle(nodes[i].right);
        nodes[i] = std::move(x);
        return i;
    }

    S joined(const Node& a, const Node& b) const {
        if constexpr (custom) {
            if (a.hi < b.lo) return op(op(a.sum, initial(a.hi, b.lo)), b.sum);
        }
        return op(a.sum, b.sum);
    }

    int branch(int a, int b) {
        return make({nodes[a].lo, nodes[b].hi, joined(nodes[a], nodes[b]), a, b});
    }

    int pull(int i, int a, int b) {
        Node& t = nodes[i];
        t.left = a;
        t.right = b;
        t.lo = nodes[a].lo;
        t.hi = nodes[b].hi;
        t.sum = joined(nodes[a], nodes[b]);
        return i;
    }

    int build(const std::vector<S>& v, I l, I r) {
        if (l == r) return -1;
        if (l + 1 == r) return make({l, r, v[l]});
        U bit = top_bit(U(l) ^ U(r - 1));
        I m = I(U(r - 1) & ~(bit - 1));
        int a = build(v, l, m);
        int b = build(v, m, r);
        return branch(a, b);
    }

    template<bool Multiply>
    int write(int i, I p, S& x) {
        if (i < 0) {
            if constexpr (Multiply && custom) x = op(initial(p, p + 1), x);
            return make({p, p + 1, std::move(x)});
        }
        I lo = nodes[i].lo;
        U bit = top_bit(U(lo) ^ U(nodes[i].hi - 1));
        U diff = U(lo) ^ U(p);
        if (top_bit(diff) > bit) {
            int j = write<Multiply>(-1, p, x);
            return p < lo ? branch(j, i) : branch(i, j);
        }
        if (!bit) {
            if constexpr (Multiply) nodes[i].sum = op(nodes[i].sum, x);
            else nodes[i].sum = std::move(x);
            return i;
        }
        // Keep indices, never references into the pool, across an insertion.
        int a = nodes[i].left, b = nodes[i].right;
        if (diff & bit) b = write<Multiply>(b, p, x);
        else a = write<Multiply>(a, p, x);
        return pull(i, a, b);
    }

    int erase(int i, I l, I r) {
        if (i < 0 || r <= nodes[i].lo || nodes[i].hi <= l) return i;
        if (l <= nodes[i].lo && nodes[i].hi <= r) {
            recycle(i);
            return -1;
        }
        int a = erase(nodes[i].left, l, r);
        int b = erase(nodes[i].right, l, r);
        if (a >= 0 && b >= 0) return pull(i, a, b);
        nodes[i].left = nodes[i].right = -1;
        recycle(i);
        return a < 0 ? b : a;
    }

    S query(int i, I l, I r) const {
        if (i < 0 || r <= nodes[i].lo || nodes[i].hi <= l) return initial(l, r);
        const Node& t = nodes[i];
        if (l <= t.lo && t.hi <= r) {
            if constexpr (custom) {
                if (l < t.lo || t.hi < r)
                    return op(op(initial(l, t.lo), t.sum), initial(t.hi, r));
            }
            return t.sum;
        }
        I m = nodes[t.right].lo;
        if (r <= m) return query(t.left, l, r);
        if (m <= l) return query(t.right, l, r);
        return op(query(t.left, l, m), query(t.right, m, r));
    }

    template<bool Right>
    static S append(const S& acc, const S& x) {
        if constexpr (Right) return op(acc, x);
        else return op(x, acc);
    }

    // The first failure may lie strictly inside an unmaterialized gap.
    template<bool Right, class F>
    static bool gap(I& pos, I end, S& acc, F& f) {
        if constexpr (custom) {
            if (pos == end) return true;
            auto candidate = [&](I x) {
                return append<Right>(acc, Right ? initial(pos, x) : initial(x, pos));
            };
            S next = candidate(end);
            if (!f(next)) {
                I ok = pos, ng = end;
                while ((Right ? U(ng) - U(ok) : U(ok) - U(ng)) > 1) {
                    I mid = Right ? ok + I((U(ng) - U(ok)) / 2)
                                  : ok - I((U(ok) - U(ng)) / 2);
                    if (f(candidate(mid))) ok = mid;
                    else ng = mid;
                }
                pos = ok;
                return false;
            }
            acc = std::move(next);
        }
        pos = end;
        return true;
    }

    template<bool Right, class F>
    bool scan(int i, I& pos, S& acc, F& f) const {
        const Node& t = nodes[i];
        if (Right ? t.hi <= pos : pos <= t.lo) return true;
        if (Right ? pos <= t.lo : t.hi <= pos) {
            if (!gap<Right>(pos, Right ? t.lo : t.hi, acc, f)) return false;
            S next = append<Right>(acc, t.sum);
            if (f(next)) {
                pos = Right ? t.hi : t.lo;
                acc = std::move(next);
                return true;
            }
            if (t.left < 0) return false;
        }
        return scan<Right>(Right ? t.left : t.right, pos, acc, f)
            && scan<Right>(Right ? t.right : t.left, pos, acc, f);
    }

public:
    dynamic_segtree() = default;
    explicit dynamic_segtree(I n) : dynamic_segtree(0, n) {}
    dynamic_segtree(I l, I r) : low(l), high(r) { assert(l <= r); }
    explicit dynamic_segtree(const std::vector<S>& v) : high(I(v.size())) {
        reserve(v.size());
        root = build(v, 0, high);
    }

    void reserve(std::size_t q) {
        assert(q <= (std::size_t(std::numeric_limits<int>::max()) + 1) / 2);
        if (q) nodes.reserve(2 * q - 1);
    }
    void set(I p, S x) {
        assert(low <= p && p < high);
        root = write<false>(root, p, x);
    }
    void multiply(I p, S x) {
        assert(low <= p && p < high);
        root = write<true>(root, p, x);
    }
    void reset(I l, I r) {
        assert(low <= l && l <= r && r <= high);
        if (l < r) root = erase(root, l, r);
    }
    S get(I p) const {
        assert(low <= p && p < high);
        int i = root;
        while (i >= 0) {
            const Node& t = nodes[i];
            if (p < t.lo || t.hi <= p) break;
            if (t.left < 0) return t.sum;
            i = p < nodes[t.right].lo ? t.left : t.right;
        }
        return initial(p, p + 1);
    }
    S prod(I l, I r) const {
        assert(low <= l && l <= r && r <= high);
        return l == r ? e() : query(root, l, r);
    }
    S all_prod() const { return prod(low, high); }

    template<bool (*f)(S)> I max_right(I l) const { return max_right(l, f); }
    template<class F> I max_right(I l, F f) const {
        assert(low <= l && l <= high && f(e()));
        S acc = e();
        if (root < 0 || scan<true>(root, l, acc, f)) gap<true>(l, high, acc, f);
        return l;
    }
    template<bool (*f)(S)> I min_left(I r) const { return min_left(r, f); }
    template<class F> I min_left(I r, F f) const {
        assert(low <= r && r <= high && f(e()));
        S acc = e();
        if (root < 0 || scan<false>(root, r, acc, f)) gap<false>(r, low, acc, f);
        return r;
    }
};
