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
    // Small values can share a leaf. No algebraic properties beyond the
    // monoid laws are assumed. Coordinate-dependent gaps use the binary tree.
    static constexpr bool packed = !custom && sizeof(S) <= 8 &&
        std::is_trivially_copyable_v<S> && std::is_trivially_default_constructible_v<S> &&
        std::is_trivially_copy_assignable_v<S>;
    static constexpr int B = 15;
    struct Bucket {
        I key[B + 1];
        S val[B + 1];
    };
    // With packed values, each slot is one cache line. A leaf of 2..15
    // points uses one head and at most three extra slots of four points.
    struct Head {
        I key[3];
        S val[3];
        int more[3];
    };
    struct Part {
        I key[4];
        S val[4];
    };
    union alignas(64) Slot {
        Node child[2];
        Head head;
        Part part;
        Slot(Node&& a, Node&& b) : child{std::move(a), std::move(b)} {}
        Slot(const Head& b) : head(b) {}
        Slot(const Part& b) : part(b) {}
    };
    struct alignas(sizeof(Node) == 32 ? 64 : alignof(Node)) Children {
        Node child[2];
        Children(Node&& a, Node&& b) : child{std::move(a), std::move(b)} {}
    };
    using Pair = std::conditional_t<packed, Slot, Children>;
    I low = 0, high = 0;
    Node root{0, 0, e()};
    int unused = -1;
    std::vector<Pair> pool;

    void release(int i) {
        // Only used for packed data. Restore the child member before
        // pushing the slot onto the same free list as internal nodes.
        pool[i] = Pair(Node{0, 0, e()}, Node{0, 0, e()});
        pool[i].child[0].lo = unused;
        unused = i;
    }

    void recycle(int i) {
        if constexpr (packed) {
            if (i < -1) {
                int head = -2 - i;
                for (int k : pool[head].head.more)
                    if (k >= 0) release(k);
                release(head);
                return;
            }
        }
        if (i < 0) return;
        pool[i].child[0].lo = unused;
        unused = i;
    }

    // Free a detached subtree lazily, one level per allocation.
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

    // kids >= 0 indexes a pair of children, -1 is a single point (or
    // the empty root), and -2-i denotes a packed leaf in slot i. A leaf
    // reuses the shift field for its point count.
    static bool block(const Node& t) { return packed && t.kids < -1; }

    Bucket load(const Node& t) const {
        Bucket b{};
        const Head& h = pool[-2 - t.kids].head;
        for (int i = 0; i < 3; ++i) {
            b.key[i] = h.key[i];
            b.val[i] = h.val[i];
        }
        for (int i = 3; i < t.shift; i += 4) {
            const Part& p = pool[h.more[(i - 3) / 4]].part;
            for (int j = 0; j < 4; ++j) {
                b.key[i + j] = p.key[j];
                b.val[i + j] = p.val[j];
            }
        }
        return b;
    }

    // Keep the old slots when possible. All arguments point outside pool,
    // as make() can relocate the entire pool.
    Node store(const I* p, const S* v, int n, int old = -1) {
        if (n == 1) {
            recycle(old);
            return {p[0], p[0] + 1, v[0]};
        }
        Head h = old < -1 ? pool[-2 - old].head : Head{{}, {}, {-1, -1, -1}};
        for (int i = 0; i < 3 && i < n; ++i) {
            h.key[i] = p[i];
            h.val[i] = v[i];
        }
        for (int i = 3; i < B; i += 4) {
            int& k = h.more[(i - 3) / 4];
            if (i >= n) {
                if (k >= 0) release(k);
                k = -1;
                continue;
            }
            Part a{};
            for (int j = 0; j < 4 && i + j < n; ++j) {
                a.key[j] = p[i + j];
                a.val[j] = v[i + j];
            }
            if (k < 0) k = make(Pair(a));
            else pool[k].part = a;
        }
        S sum = v[0];
        for (int i = 1; i < n; ++i) sum = op(sum, v[i]);
        if (old == -1) old = -2 - make(Pair(h));
        else pool[-2 - old].head = h;
        return {p[0], p[n - 1] + 1, sum, old, n};
    }

    Node branch(Node a, Node b, int h) {
        S sum = joined(a, b);
        int i = make({std::move(a), std::move(b)});
        return {pool[i].child[0].lo, pool[i].child[1].hi, std::move(sum), i, h};
    }

    Node build_packed(const std::vector<S>& v, I l, I r) {
        if (r - l <= B) {
            Bucket b{};
            for (I i = l; i < r; ++i) {
                b.key[i - l] = i;
                b.val[i - l] = v[i];
            }
            return store(b.key, b.val, int(r - l));
        }
        int h = highest(U(l) ^ U(r - 1));
        I m = ((r - 1) >> h) << h;
        Node a = build_packed(v, l, m);
        Node b = build_packed(v, m, r);
        return branch(std::move(a), std::move(b), h);
    }

    template<bool Multiply>
    Node update_block(const Node& t, I p, S x) {
        if (t.kids == -1) {
            Head h{{}, {}, {-1, -1, -1}};
            int i = p > t.lo;
            h.key[i] = p;
            h.val[i] = x;
            h.key[1 - i] = t.lo;
            h.val[1 - i] = t.sum;
            S sum = op(h.val[0], h.val[1]);
            return {h.key[0], h.key[1] + 1, sum, -2 - make(Pair(h)), 2};
        }
        Bucket b = load(t);
        int n = t.shift;
        int i = 0;
        while (i < n && b.key[i] < p) ++i;
        if (i < n && b.key[i] == p) {
            if constexpr (Multiply) x = op(b.val[i], x);
            b.val[i] = x;
        } else {
            for (int j = n; j > i; --j) {
                b.key[j] = b.key[j - 1];
                b.val[j] = b.val[j - 1];
            }
            b.key[i] = p;
            b.val[i] = x;
            ++n;
        }
        if (n <= B) return store(b.key, b.val, n, t.kids);
        // Split on the highest differing bit, preserving the 64-level bound.
        int h = highest(U(b.key[0]) ^ U(b.key[B]));
        int m = 1;
        while (!((U(b.key[m]) ^ U(b.key[0])) >> h)) ++m;
        recycle(t.kids);
        Node left = store(b.key, b.val, m);
        Node right = store(b.key + m, b.val + m, n - m);
        return branch(std::move(left), std::move(right), h);
    }

    Node& locate(const int* path, int depth) {
        if (!depth) return root;
        int k = path[depth - 1];
        return pool[k >> 1].child[k & 1];
    }

    template<bool Multiply>
    void write(I p, S& x) {
        int path[64], depth = 0;
        Node* t = &root;
        while (t->kids >= 0) {
            U side = (U(t->lo) ^ U(p)) >> t->shift;
            if (side > 1) break;
            path[depth++] = 2 * t->kids + int(side);
            t = &pool[t->kids].child[side];
        }
        if (t->lo == t->hi) {
            if constexpr (Multiply && custom) x = op(initial(p, p + 1), x);
            root = {p, p + 1, std::move(x)};
            return;
        }
        if (t->kids == -1 && t->lo == p) {
            if constexpr (Multiply) t->sum = op(t->sum, x);
            else t->sum = std::move(x);
        } else {
            // Save indices rather than pointers across reallocations.
            if constexpr (packed) {
                if (t->kids < 0) {
                    Node updated = update_block<Multiply>(*t, p, x);
                    locate(path, depth) = std::move(updated);
                } else insert_branch(path, depth, *t, p, x);
            } else {
                if constexpr (Multiply && custom) x = op(initial(p, p + 1), x);
                insert_branch(path, depth, *t, p, x);
            }
        }
        while (depth) {
            const Node* c = pool[path[--depth] >> 1].child;
            Node& parent = locate(path, depth);
            if constexpr (packed && std::is_integral_v<S>) {
                S sum = joined(c[0], c[1]);
                if (parent.sum == sum && parent.lo == c[0].lo && parent.hi == c[1].hi) break;
                parent.sum = sum;
                parent.lo = c[0].lo;
                parent.hi = c[1].hi;
            } else pull(parent, c);
        }
    }

    void insert_branch(const int* path, int depth, Node& t, I p, S& x) {
        Node point{p, p + 1, std::move(x)};
        int h = highest(U(t.lo) ^ U(p));
        int i = p < t.lo ? make({std::move(point), std::move(t)})
                         : make({std::move(t), std::move(point)});
        Node& parent = locate(path, depth);
        parent.kids = i;
        parent.shift = h;
        pull(parent, pool[i].child);
    }

    bool erase(Node& t, I l, I r) {
        if (r <= t.lo || t.hi <= l) return false;
        if (l <= t.lo && t.hi <= r) return true;
        if constexpr (packed) {
            if (block(t)) {
                Bucket b = load(t);
                int n = 0;
                for (int j = 0; j < t.shift; ++j) {
                    if (b.key[j] < l || r <= b.key[j]) {
                        b.key[n] = b.key[j];
                        b.val[n++] = b.val[j];
                    }
                }
                if (n < t.shift) t = store(b.key, b.val, n, t.kids);
                return false;
            }
        }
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

    S slice(const Node& t, I l, I r) const {
        if constexpr (packed) {
            if (block(t) && (l > t.lo || r < t.hi)) {
                Bucket b = load(t);
                S sum = e();
                for (int i = 0; i < t.shift; ++i)
                    if (l <= b.key[i] && b.key[i] < r) sum = op(sum, b.val[i]);
                return sum;
            }
        }
        return padded(t, l, r);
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
        if constexpr (packed && std::is_integral_v<S>) {
            S part = take ? c[Suffix].sum : e();
            if constexpr (Suffix) acc = op(part, acc);
            else acc = op(acc, part);
        } else if (take) {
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
            if (block(*t) || (l <= t->lo && t->hi <= r)) return slice(*t, l, r);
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
        while (!block(*a) && !block(*b) && l > a->lo && r < b->hi) {
            step<true>(a, l, x, x_edge);
            step<false>(b, r, y, y_edge);
        }
        while (!block(*a) && l > a->lo) step<true>(a, l, x, x_edge);
        while (!block(*b) && r < b->hi) step<false>(b, r, y, y_edge);
        return op(op(slice(*a, l, x_edge), x), op(y, slice(*b, y_edge, r)));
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
    bool scan_block(const Node& t, I& pos, S& acc, F& f) const {
        Bucket b = load(t);
        for (int j = 0; j < t.shift; ++j) {
            int i = Right ? j : t.shift - 1 - j;
            if (Right ? b.key[i] < pos : b.key[i] >= pos) continue;
            S x = append<Right>(acc, b.val[i]);
            if (!f(x)) {
                pos = Right ? b.key[i] : b.key[i] + 1;
                return false;
            }
            acc = x;
        }
        pos = Right ? t.hi : t.lo;
        return true;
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
            if constexpr (packed) if (block(*u)) return scan_block<Right>(*u, pos, acc, f);
            gap<Right>(pos, Right ? u->lo : u->hi, acc, f);
            return false;
        }
        if constexpr (packed) if (block(t)) return scan_block<Right>(t, pos, acc, f);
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
        if (high) {
            if constexpr (packed) root = build_packed(v, 0, high);
            else root = build(v);
        }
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
        if constexpr (packed) {
            if (block(*t)) {
                Bucket b = load(*t);
                for (int j = 0; j < t->shift; ++j) if (b.key[j] == p) return b.val[j];
                return e();
            }
        }
        if (t->lo == p && t->lo < t->hi) return t->sum;
        return initial(p, p + 1);
    }
    S prod(I l, I r) const {
        assert(low <= l && l <= r && r <= high);
        if (l == r) return e();
        if (l + 1 == r) return get(l);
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
