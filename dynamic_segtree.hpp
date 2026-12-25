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

    // [lo,hi) spans the stored points. A compressed branch tests one bit.
    struct Node {
        I lo, hi;
        S sum;
        int kids = -1, shift = 0;
    };
    // With 32-byte nodes each pair fits one 64-byte cache line.
    struct alignas(sizeof(Node) == 32 ? 64 : alignof(Node)) Pair {
        Node child[2];
        Pair(Node&& a, Node&& b) : child{std::move(a), std::move(b)} {}
    };
    I low = 0, high = 0;
    Node root{0, 0, e()};
    int unused = -1;
    std::vector<Pair> pool;

    void recycle(int i) {
        if (i < 0) return;
        // A detached pair no longer needs its lower bound.
        pool[i].child[0].lo = unused;
        unused = i;
    }

    // Defer traversing detached pairs until their storage is needed.
    int make(Pair&& p) {
        if (unused < 0) {
            assert(pool.size() < std::size_t(std::numeric_limits<int>::max() / 2));
            pool.push_back(std::move(p));
            return int(pool.size()) - 1;
        }
        int i = unused;
        Node* c = pool[i].child;
        unused = int(c[0].lo);
        recycle(c[0].kids);
        recycle(c[1].kids);
        pool[i] = std::move(p);
        return i;
    }

    static S joined(const Node& a, const Node& b) {
        if constexpr (custom) {
            if (a.hi < b.lo) return op(op(a.sum, initial(a.hi, b.lo)), b.sum);
        }
        return op(a.sum, b.sum);
    }

    static void pull(Node& t, const Node* c) {
        t.lo = c[0].lo;
        t.hi = c[1].hi;
        t.sum = joined(c[0], c[1]);
    }

    static int highest(U x) { return 63 - __builtin_clzll(x); }

    // Merge adjacent aligned blocks of equal size, then fold the tail
    // from right to left to match the branching bits of the sparse tree.
    Node build(const std::vector<S>& v) {
        for (I p = 0; p + 1 < high; p += 2)
            pool.emplace_back(Node{p, p + 1, v[p]}, Node{p + 1, p + 2, v[p + 1]});
        Node tail = high % 2 ? Node{high - 1, high, v.back()} : Node{0, 0, e()};
        int first = 0;
        for (int h = 0, count = int(high / 2); count; ++h, count >>= 1) {
            auto parent = [&](int k) -> Node {
                const Node* c = pool[k].child;
                return {c[0].lo, c[1].hi, op(c[0].sum, c[1].sum), k, h};
            };
            int next = int(pool.size());
            for (int i = 0; i + 1 < count; i += 2)
                pool.emplace_back(parent(first + i), parent(first + i + 1));
            if (count & 1) {
                Node x = parent(first + count - 1);
                if (tail.lo == tail.hi) tail = std::move(x);
                else {
                    Node t{x.lo, high, op(x.sum, tail.sum), int(pool.size()), h + 1};
                    pool.emplace_back(std::move(x), std::move(tail));
                    tail = std::move(t);
                }
            }
            first = next;
        }
        return tail;
    }

    template<bool Multiply>
    void write(I p, S& x) {
        // Each descent consumes a distinct bit. Save indices across reallocations.
        int path[64], depth = 0;
        Node* t = &root;
        while (t->kids >= 0) {
            // A higher differing bit creates a branch above this subtree.
            U side = (U(t->lo) ^ U(p)) >> t->shift;
            if (side > 1) break;
            path[depth++] = 2 * t->kids + int(side);
            t = &pool[t->kids].child[side];
        }
        if (t->lo == p && t->kids < 0 && t->lo < t->hi) {
            if constexpr (Multiply) t->sum = op(t->sum, x);
            else t->sum = std::move(x);
        } else {
            if constexpr (Multiply && custom) x = op(initial(p, p + 1), x);
            Node point{p, p + 1, std::move(x)};
            if (t->lo == t->hi) {
                root = std::move(point);
                return;
            }
            int h = highest(U(t->lo) ^ U(p));
            int i = p < t->lo ? make({std::move(point), std::move(*t)})
                              : make({std::move(*t), std::move(point)});
            // make() may have invalidated t. The root lives outside the pool.
            if (depth) {
                int k = path[depth - 1];
                t = &pool[k >> 1].child[k & 1];
            }
            t->kids = i;
            t->shift = h;
            pull(*t, pool[i].child);
        }
        // The path gives both the parent and its child pair directly.
        while (depth) {
            const Node* c = pool[path[--depth] >> 1].child;
            Node& parent = depth ? pool[path[depth - 1] >> 1].child[path[depth - 1] & 1] : root;
            pull(parent, c);
        }
    }

    bool erase(Node& t, I l, I r) {
        if (r <= t.lo || t.hi <= l) return false;
        if (l <= t.lo && t.hi <= r) return true;
        int i = t.kids;
        Node* c = pool[i].child;
        bool drop_left = l < c[0].hi && erase(c[0], l, r);
        bool drop_right = c[1].lo < r && erase(c[1], l, r);
        if (drop_left || drop_right) {
            // Both cannot disappear: the parent would have been fully covered.
            Node& keep = c[drop_left];
            t = std::move(keep);
            keep.kids = -1;
            recycle(i);
        } else pull(t, c);
        return false;
    }

    static S padded(const Node& t, I l, I r) {
        if constexpr (custom) {
            if (l < t.lo) {
                S x = op(initial(l, t.lo), t.sum);
                return t.hi < r ? op(x, initial(t.hi, r)) : x;
            }
            if (t.hi < r) return op(t.sum, initial(t.hi, r));
        }
        return t.sum;
    }

    // Grow the suffix towards l, or the prefix towards r. Include the gap
    // to the previous piece, which may have been compressed out of the tree.
    template<bool Suffix>
    void step(const Node*& t, I bound, S& acc, I& edge) const {
        const Node* c = pool[t->kids].child;
        bool take = Suffix ? bound < c[0].hi : bound > c[1].lo;
        if (take) {
            if constexpr (Suffix) {
                acc = op(padded(c[1], c[1].lo, edge), acc);
                edge = c[1].lo;
            } else {
                acc = op(acc, padded(c[0], edge, c[0].hi));
                edge = c[0].hi;
            }
        }
        t = &c[Suffix ? !take : take];
    }

    S query(I l, I r) const {
        const Node* t = &root;
        while (true) {
            if (r <= t->lo || t->hi <= l) return initial(l, r);
            if (l <= t->lo && t->hi <= r) return padded(*t, l, r);
            const Node* c = pool[t->kids].child;
            if (r <= c[1].lo) t = c;
            else if (l >= c[0].hi) t = c + 1;
            else break;
        }
        // The query intersects both children. Interleave independent descents.
        const Node* a = pool[t->kids].child;
        const Node* b = a + 1;
        I x_edge = b->lo, y_edge = b->lo;
        S x = e(), y = e();
        while (l > a->lo && r < b->hi) {
            step<true>(a, l, x, x_edge);
            step<false>(b, r, y, y_edge);
        }
        while (l > a->lo) step<true>(a, l, x, x_edge);
        while (r < b->hi) step<false>(b, r, y, y_edge);
        return op(op(padded(*a, l, x_edge), x), op(y, padded(*b, y_edge, r)));
    }

    template<bool Right>
    static S append(const S& acc, const S& x) {
        if constexpr (Right) return op(acc, x);
        else return op(x, acc);
    }

    // The first failure may lie strictly inside an unmaterialized gap.
    template<bool Right, class F>
    static void gap(I& pos, I end, const S& acc, F& f) {
        if constexpr (custom) {
            if (pos == end) return;
            auto candidate = [&](I x) {
                return append<Right>(acc, Right ? initial(pos, x) : initial(x, pos));
            };
            if (!f(candidate(end))) {
                // All valid endpoints lie within span steps of ok, excluding
                // the far end. Round the next span up on either outcome.
                I ok = pos;
                U span = Right ? U(end) - U(pos) : U(pos) - U(end);
                while (span > 1) {
                    I half = I(span >> 1);
                    I mid = Right ? ok + half : ok - half;
                    if (f(candidate(mid))) ok = mid;
                    span -= U(half);
                }
                pos = ok;
                return;
            }
        }
        pos = end;
    }

    // Test a whole subtree including the gap on its near side. Upon failure,
    // postpone the binary search inside that gap until we reach a leaf.
    template<bool Right>
    static S extend(const S& acc, const Node& t, I pos) {
        if constexpr (custom) {
            if constexpr (Right) return op(acc, padded(t, pos, t.hi));
            else return op(padded(t, t.lo, pos), acc);
        } else return append<Right>(acc, t.sum);
    }

    template<bool Right, class F>
    bool scan(const Node& t, I& pos, S& acc, F& f) const {
        if (Right ? t.hi <= pos : pos <= t.lo) return true;
        if (Right ? pos <= t.lo : t.hi <= pos) {
            S next = extend<Right>(acc, t, pos);
            if (f(next)) {
                pos = Right ? t.hi : t.lo;
                acc = std::move(next);
                return true;
            }
            const Node* u = &t;
            while (u->kids >= 0) {
                const Node* c = pool[u->kids].child;
                const Node& first = c[!Right];
                S part = extend<Right>(acc, first, pos);
                bool take = f(part);
                if (take) {
                    acc = std::move(part);
                    if constexpr (custom) pos = Right ? first.hi : first.lo;
                }
                u = &c[Right ? take : !take];
            }
            gap<Right>(pos, Right ? u->lo : u->hi, acc, f);
            return false;
        }
        const Node* c = pool[t.kids].child;
        if ((Right ? pos < c[0].hi : c[1].lo < pos) && !scan<Right>(c[!Right], pos, acc, f))
            return false;
        return scan<Right>(c[Right], pos, acc, f);
    }

public:
    dynamic_segtree() = default;
    explicit dynamic_segtree(I n) : dynamic_segtree(0, n) {}
    dynamic_segtree(I l, I r) : low(l), high(r) { assert(l <= r); }
    explicit dynamic_segtree(const std::vector<S>& v) : high(I(v.size())) {
        reserve(v.size());
        if (high) root = build(v);
    }

    void reserve(std::size_t q) {
        assert(q <= (std::size_t(std::numeric_limits<int>::max()) + 1) / 2);
        if (q) pool.reserve(q - 1);
    }
    void set(I p, S x) {
        assert(low <= p && p < high);
        write<false>(p, x);
    }
    void multiply(I p, S x) {
        assert(low <= p && p < high);
        write<true>(p, x);
    }
    void reset(I l, I r) {
        assert(low <= l && l <= r && r <= high);
        if (l < r && root.lo < root.hi && erase(root, l, r)) {
            recycle(root.kids);
            root = {0, 0, e()};
        }
    }
    S get(I p) const {
        assert(low <= p && p < high);
        const Node* t = &root;
        while (t->kids >= 0) {
            U side = (U(p) ^ U(t->lo)) >> t->shift;
            if (side > 1) return initial(p, p + 1);
            t = &pool[t->kids].child[side];
        }
        if (t->lo == p && t->lo < t->hi) return t->sum;
        return initial(p, p + 1);
    }
    S prod(I l, I r) const {
        assert(low <= l && l <= r && r <= high);
        if (l == r) return e();
        if (root.lo == root.hi) return initial(l, r);
        return query(l, r);
    }
    S all_prod() const {
        if constexpr (custom) return root.lo == root.hi ? initial(low, high) : padded(root, low, high);
        else return root.sum;
    }

    template<bool (*f)(S)> I max_right(I l) const { return max_right(l, f); }
    template<class F> I max_right(I l, F f) const {
        assert(low <= l && l <= high && f(e()));
        S acc = e();
        if (root.lo == root.hi || scan<true>(root, l, acc, f)) gap<true>(l, high, acc, f);
        return l;
    }
    template<bool (*f)(S)> I min_left(I r) const { return min_left(r, f); }
    template<class F> I min_left(I r, F f) const {
        assert(low <= r && r <= high && f(e()));
        S acc = e();
        if (root.lo == root.hi || scan<false>(root, r, acc, f)) gap<false>(r, low, acc, f);
        return r;
    }
};
