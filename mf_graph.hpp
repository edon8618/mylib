#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/mf_graph.md
// Standalone max-flow engine. ACL-like interface, C++17.
// Namespace avoids collisions with atcoder::mf_graph.
// Signed integral capacity required for lower-bound adapters.
#include <algorithm>
#include <cstdint>
#include <limits>
#include <queue>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace flow_core {
namespace detail {
using Wide = __int128_t;
template<class Cap> struct Dinic {
    static_assert(std::is_integral<Cap>::value && std::is_signed<Cap>::value,
                  "Cap must be a signed integral type");
    struct Arc {int to; Cap cap;};
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<Arc> arcs;
    std::vector<int> level, ptr;
    explicit Dinic(int n_) : n(n_), adj(n_), level(n_), ptr(n_) {}
    int add_edge(int u, int v, Cap forward, Cap backward = 0) {
        if (forward < 0 || backward < 0) throw std::invalid_argument("negative residual capacity");
        int id = (int)arcs.size();
        adj[u].push_back(id);
        arcs.push_back({v, forward});
        adj[v].push_back(id + 1);
        arcs.push_back({u, backward});
        return id;
    }
    bool bfs(int s, int t) {
        std::fill(level.begin(), level.end(), -1);
        std::queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int id : adj[v]) {
                const auto &e = arcs[id];
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] != -1;
    }
    // Iterative blocking-flow path search; avoids recursion depth O(n).
    Cap augment(int s, int t, Cap limit) {
        std::vector<int> path;
        std::vector<Cap> mn;
        int v = s;
        while (true) {
            if (v == t) {
                Cap x = mn.back();
                for (int id : path) {
                    arcs[id].cap -= x;
                    arcs[id ^ 1].cap += x;
                }
                return x;
            }
            int &i = ptr[v];
            while (i < (int)adj[v].size()) {
                int id = adj[v][i];
                if (arcs[id].cap > 0 && level[arcs[id].to] == level[v] + 1) break;
                ++i;
            }
            if (i == (int)adj[v].size()) {
                level[v] = -1;
                if (path.empty()) return 0;
                int id = path.back(); path.pop_back(); mn.pop_back();
                v = arcs[id ^ 1].to;
                ++ptr[v];
            } else {
                int id = adj[v][i];
                path.push_back(id);
                Cap cap = arcs[id].cap;
                mn.push_back(mn.empty() ? std::min(limit, cap) : std::min(mn.back(), cap));
                v = arcs[id].to;
            }
        }
    }
    Cap flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        if (s == t || limit <= 0) return 0;
        Cap ans = 0;
        while (ans < limit && bfs(s, t)) {
            std::fill(ptr.begin(), ptr.end(), 0);
            while (ans < limit) {
                Cap x = augment(s, t, limit - ans);
                if (!x) break;
                ans += x;
            }
        }
        return ans;
    }
};

template<class Cap> inline Cap checked_cap(Wide x) {
    if (x < (Wide)std::numeric_limits<Cap>::min() ||
        x > (Wide)std::numeric_limits<Cap>::max())
        throw std::overflow_error("flow quantity does not fit Cap");
    return (Cap)x;
}
 } // namespace detail

template<class Cap> class mf_graph {
    static_assert(std::is_integral<Cap>::value && std::is_signed<Cap>::value,
                  "flow_core::mf_graph: Cap must be signed integral");
public:
    struct edge { int from, to; Cap cap, flow; };
    explicit mf_graph(int n) : n_(n), net_(n) {
        if (n < 0) throw std::invalid_argument("negative number of vertices");
    }
    int add_edge(int from, int to, Cap cap) {
        return add_residual_edge(from, to, cap, 0);
    }
    // Advanced API for adapters: residual forward/backward capacities.
    // get_edge(id).flow is the current backward residual capacity.
    int add_residual_edge(int from, int to, Cap forward, Cap backward) {
        check_vertex(from); check_vertex(to);
        if (forward < 0 || backward < 0) throw std::invalid_argument("negative capacity");
        detail::checked_cap<Cap>((detail::Wide)forward + backward);
        int arc_id = net_.add_edge(from, to, forward, backward);
        int id = (int)ids_.size();
        ids_.push_back({from, to, arc_id});
        return id;
    }
    Cap flow(int s, int t) {
        return flow(s, t, std::numeric_limits<Cap>::max());
    }
    Cap flow(int s, int t, Cap flow_limit) {
        check_vertex(s); check_vertex(t);
        if (s == t) throw std::invalid_argument("s and t must differ");
        if (flow_limit < 0) throw std::invalid_argument("negative flow limit");
        return net_.flow(s, t, flow_limit);
    }
    edge get_edge(int i) const {
        if (i < 0 || i >= (int)ids_.size()) throw std::out_of_range("edge index");
        const auto &a = ids_[i];
        Cap fwd = net_.arcs[a.arc].cap;
        Cap rev = net_.arcs[a.arc ^ 1].cap;
        return {a.from, a.to, detail::checked_cap<Cap>((detail::Wide)fwd + rev), rev};
    }
    std::vector<edge> edges() const {
        std::vector<edge> result;
        result.reserve(ids_.size());
        for (int i = 0; i < (int)ids_.size(); ++i) result.push_back(get_edge(i));
        return result;
    }
    void change_edge(int i, Cap new_cap, Cap new_flow) {
        if (new_cap < 0 || new_flow < 0 || new_flow > new_cap)
            throw std::invalid_argument("invalid edge flow/capacity");
        if (i < 0 || i >= (int)ids_.size()) throw std::out_of_range("edge index");
        int id = ids_[i].arc;
        net_.arcs[id].cap = new_cap - new_flow;
        net_.arcs[id ^ 1].cap = new_flow;
    }
    std::vector<bool> min_cut(int s) const {
        check_vertex(s);
        std::vector<bool> seen(n_, false);
        std::queue<int> q;
        seen[s] = true; q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int id : net_.adj[v]) {
                int to = net_.arcs[id].to;
                if (!seen[to] && net_.arcs[id].cap > 0) {
                    seen[to] = true; q.push(to);
                }
            }
        }
        return seen;
    }
private:
    struct Id { int from, to, arc; };
    int n_;
    detail::Dinic<Cap> net_;
    std::vector<Id> ids_;
    void check_vertex(int v) const {
        if (v < 0 || v >= n_) throw std::out_of_range("vertex index");
    }
};
} // namespace flow_core
