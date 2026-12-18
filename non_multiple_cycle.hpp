#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/non_multiple_cycle.md
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

// Undirected graph (0-indexed). Returns vertices of a simple cycle whose
// length is not divisible by a, in cyclic order, without repeating the start.
// Empty iff no such cycle exists. a >= 1. Parallel edges / loops supported.
// Deterministic: O(N + M log(M+1)) time, O(N+M) space.
namespace non_multiple_cycle_detail {
struct Heap {
    struct Node {
        int top=0, bot=0, l=0, r=0, rank=0, mn=0, alt=0;
    };
    const std::vector<int>& dep;
    const std::vector<int>& rem;
    std::vector<Node> h;
    Heap(const std::vector<int>& d, const std::vector<int>& r, int m)
        : dep(d), rem(r) { h.reserve(m+1); h.emplace_back(); }
    int depth(int i) const { return dep[h[i].top]; }
    int residue(int i) const { return rem[h[i].top]; }
    int make(int top, int bot) {
        int i = (int)h.size();
        h.push_back({top,bot,0,0,1,i,0});
        return i;
    }
    int deeper(int x, int y) const {
        if (!x) return y;
        if (!y) return x;
        return depth(x)>=depth(y)?x:y;
    }
    int shallower(int x, int y) const {
        if (!x) return y;
        if (!y) return x;
        return depth(x)<=depth(y)?x:y;
    }
    // Deepest top with residue != r, or 0.
    int bad(int x, int r) const {
        return !x || residue(x)!=r ? x : h[x].alt;
    }
    void pull(int x) {
        auto &z=h[x];
        if (h[z.l].rank < h[z.r].rank) std::swap(z.l,z.r);
        z.rank=h[z.r].rank+1;
        z.mn=shallower(x,shallower(h[z.l].mn,h[z.r].mn));
        z.alt=deeper(bad(z.l,residue(x)),bad(z.r,residue(x)));
    }
    int meld(int x, int y) {
        if (!x || !y) return x?x:y;
        if (depth(x)<depth(y)) std::swap(x,y);
        h[x].r=meld(h[x].r,y);
        pull(x);
        return x;
    }
    int pop(int x) { return meld(h[x].l,h[x].r); }
    // All edges represented by A and B have tops strictly above x;
    // their bottom vertices have LCA x (across groups).
    std::pair<int,int> witness(int A, int B, int x) const {
        if (!A || !B) return {0,0};
        int i=bad(A,rem[x]), j=h[B].mn;
        if (i && depth(i)>=depth(j)) return {i,j};
        i=bad(B,rem[x]); j=h[A].mn;
        if (i && depth(i)>=depth(j)) return {i,j};
        return {0,0};
    }
};
} // namespace non_multiple_cycle_detail

inline std::vector<int> find_non_multiple_cycle(
    int n, const std::vector<std::pair<int,int>>& edges, long long a) {
    assert(n>=0 && a>=1);
    if (a==1) return {};
    const int m=(int)edges.size();
    struct Arc { int to, id; };
    std::vector<int> off(n+1);
    for (auto [u,v]:edges) {
        assert(0<=u && u<n && 0<=v && v<n);
        if (u==v) return {u};
        ++off[u+1]; ++off[v+1];
    }
    std::partial_sum(off.begin(),off.end(),off.begin());
    std::vector<Arc> adj(2*m);
    std::vector<int> it=off;
    for (int i=0;i<m;++i) {
        auto [u,v]=edges[i];
        adj[it[u]++]={v,i}; adj[it[v]++]={u,i};
    }
    it=off;
    std::vector<int> par(n,-1), pe(n,-1), dep(n,-1), order, st;
    order.reserve(n); st.reserve(n);
    int k=0;
    for (int s=0;s<n;++s) if (dep[s]<0) {
        dep[s]=0; order.push_back(s); st.push_back(s);
        while (!st.empty()) {
            int u=st.back();
            if (it[u]==off[u+1]) { st.pop_back(); continue; }
            auto [v,id]=adj[it[u]++];
            if (id==pe[u]) continue;
            if (dep[v]<0) {
                dep[v]=dep[u]+1; par[v]=u; pe[v]=id;
                order.push_back(v); st.push_back(v);
            } else if (dep[v]<dep[u]) {
                ++k;
                if ((dep[u]-dep[v]+1)%a) {
                    std::vector<int> ans;
                    for (int x=u;;x=par[x]) {
                        ans.push_back(x);
                        if (x==v) break;
                    }
                    return ans;
                }
            }
        }
    }
    if (k<2 || a==2) return {};
    // 2*l is divisible by a iff l is divisible by q.
    const long long q=a/std::gcd(a,2LL);
    std::vector<int> rem(n), roots(n);
    for (int i=0;i<n;++i) rem[i]=(int)(dep[i]%q);
    non_multiple_cycle_detail::Heap hp(dep,rem,k);
    auto restore=[&](int i,int j,int x) {
        // Arrange top(i) above or equal to top(j).
        if (hp.depth(i)>hp.depth(j)) std::swap(i,j);
        int u=hp.h[i].top, v=hp.h[i].bot;
        int s=hp.h[j].top, t=hp.h[j].bot;
        std::vector<int> ans;
        for (int y=v;y!=x;y=par[y]) ans.push_back(y);
        ans.push_back(x);
        int p=(int)ans.size();
        for (int y=t;y!=x;y=par[y]) ans.push_back(y);
        std::reverse(ans.begin()+p,ans.end());
        // Back edge t -> s, then tree path s -> u.
        for (int y=s;;y=par[y]) {
            ans.push_back(y);
            if (y==u) break;
        }
        // Closing edge u -> v.
        return ans;
    };
    for (int z=n;z-->0;) {
        int v=order[z];
        int r=roots[v];
        // A separate group for every back edge ending at v.
        for (int p=off[v];p<off[v+1];++p) {
            auto [u,id]=adj[p];
            if (id==pe[v] || dep[u]>=dep[v]) continue;
            int t=hp.make(u,v);
            auto [i,j]=hp.witness(r,t,v);
            if (i) return restore(i,j,v);
            r=hp.meld(r,t);
        }
        int x=par[v];
        if (x<0) continue;
        // Exclude back edges whose tree paths stop at x, since their
        // overlap with a different child group at x would be empty.
        while (r && hp.depth(r)>=dep[x]) r=hp.pop(r);
        if (!r) continue;
        auto [i,j]=hp.witness(roots[x],r,x);
        if (i) return restore(i,j,x);
        roots[x]=hp.meld(roots[x],r);
    }
    return {};
}
