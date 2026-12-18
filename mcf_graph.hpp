#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/mcf_graph.md
// Standalone minimum-cost flow with arbitrary signed costs and negative cycles.
// Uses feasible-flow optimization by integral epsilon cost-scaling.
// Namespace avoids collisions with atcoder::mcf_graph.
#include "mf_graph.hpp"
#include <deque>
#include <numeric>

namespace flow_core {
namespace detail {
template<class Cap, class Cost> struct MinCostCirculation {
    static_assert(std::is_integral<Cost>::value && std::is_signed<Cost>::value,
                  "Cost must be signed integer");
    using Wide = flow_core::detail::Wide;
    struct Arc {int to; Cap cap; Wide cost;};
    int n;
    std::vector<std::vector<int>> adj;
    std::vector<Arc> arcs;
    std::vector<Wide> price, excess;
    std::vector<int> current;
    explicit MinCostCirculation(int n_)
        : n(n_), adj(n_), price(n_, 0), excess(n_, 0), current(n_, 0) {}
    int add_edge(int from, int to, Cap forward, Cap reverse, Cost cost) {
        int id = (int)arcs.size();
        Wide c = (Wide)cost * ((Wide)n + 1);
        adj[from].push_back(id);
        arcs.push_back({to, forward, c});
        adj[to].push_back(id + 1);
        arcs.push_back({from, reverse, -c});
        return id;
    }
    Wide reduced(int id, int from) const {
        return arcs[id].cost + price[from] - price[arcs[id].to];
    }
    void push(int id, int from, Cap x) {
        if (x <= 0) return;
        arcs[id].cap -= x;
        arcs[id ^ 1].cap += x;
        int to = arcs[id].to;
        excess[from] -= (Wide)x;
        excess[to] += (Wide)x;
    }
    void refine(Wide eps) {
        // Start by saturating every negative-reduced-cost residual arc.
        // Each pair has opposite reduced costs, so check each pair once.
        for (int id = 0; id < (int)arcs.size(); id += 2) {
            int u = arcs[id ^ 1].to, v = arcs[id].to;
            Wide rc = reduced(id, u);
            if (rc < 0 && arcs[id].cap > 0) push(id, u, arcs[id].cap);
            else if (rc > 0 && arcs[id ^ 1].cap > 0) push(id ^ 1, v, arcs[id ^ 1].cap);
        }
        std::fill(current.begin(), current.end(), 0);
        std::deque<int> que;
        std::vector<unsigned char> in_queue(n, false);
        auto enqueue = [&](int v) {
            if (excess[v] > 0 && !in_queue[v]) {
                in_queue[v] = true;
                que.push_back(v);
            }
        };
        for (int v = 0; v < n; ++v) enqueue(v);
        while (!que.empty()) {
            int v = que.front();
            que.pop_front();
            in_queue[v] = false;
            while (excess[v] > 0) {
                int &pos = current[v];
                while (pos < (int)adj[v].size()) {
                    int id = adj[v][pos];
                    if (arcs[id].cap > 0 && reduced(id, v) < 0) break;
                    ++pos;
                }
                if (pos < (int)adj[v].size()) {
                    int id = adj[v][pos];
                    int to = arcs[id].to;
                    Cap amount = (Cap)std::min(excess[v], (Wide)arcs[id].cap);
                    push(id, v, amount);
                    if (to != v) enqueue(to);
                } else {
                    Wide best = -1;
                    for (int id : adj[v]) if (arcs[id].cap > 0) {
                        Wide c = reduced(id, v);
                        if (best < 0 || c < best) best = c;
                    }
                    if (best < 0)
                        throw std::logic_error("mincost cost-scaling: positive excess has no residual outgoing arc");
                    // All outgoing residual arcs have rc >= 0. Lower price so
                    // the cheapest becomes rc=-eps and all remain >=-eps.
                    price[v] -= best + eps;
                    pos = 0;
                }
            }
        }
    }
    void optimize() {
        // Integer costs multiplied by (n+1): an epsilon=1 optimal
        // circulation has no strictly negative residual cycle.
        Wide maxcost = 0;
        for (int id = 0; id < (int)arcs.size(); id += 2)
            maxcost = std::max(maxcost, arcs[id].cost >= 0 ? arcs[id].cost : -arcs[id].cost);
        if (!maxcost) return;
        Wide eps = maxcost;
        while (eps > 1) {
            eps = (eps + 3) / 4;
            refine(eps);
        }
    }
};

template<class Cost> Cost checked_cost(Wide val) {
    if (val < (Wide)std::numeric_limits<Cost>::min() ||
        val > (Wide)std::numeric_limits<Cost>::max())
        throw std::overflow_error("total flow cost does not fit Cost");
    return (Cost)val;
}
 } // namespace detail

template<class Cap, class Cost> class mcf_graph {
    static_assert(std::is_integral<Cap>::value && std::is_signed<Cap>::value,
                  "flow_core::mcf_graph: Cap must be signed integral");
    static_assert(std::is_integral<Cost>::value && std::is_signed<Cost>::value,
                  "flow_core::mcf_graph: Cost must be signed integral");
    using Wide = detail::Wide;
public:
    struct edge {int from, to; Cap cap, flow; Cost cost;};
    explicit mcf_graph(int n) : n_(n) {
        if (n < 0) throw std::invalid_argument("negative number of vertices");
    }
    int add_edge(int from, int to, Cap cap, Cost cost) {
        check_vertex(from); check_vertex(to);
        if (cap < 0) throw std::invalid_argument("negative edge capacity");
        int id = (int)es_.size();
        es_.push_back({from, to, cap, 0, cost});
        return id;
    }
    void change_edge(int i, Cap new_cap, Cap new_flow) {
        if (i < 0 || i >= (int)es_.size()) throw std::out_of_range("edge index");
        if (new_cap < 0 || new_flow < 0 || new_flow > new_cap)
            throw std::invalid_argument("invalid edge flow/capacity");
        es_[i].cap = new_cap;
        es_[i].flow = new_flow;
    }
    edge get_edge(int i) const {
        if (i < 0 || i >= (int)es_.size()) throw std::out_of_range("edge index");
        return es_[i];
    }
    std::vector<edge> edges() const { return es_; }
    // Change only circulations, keeping every vertex balance unchanged.
    // May be used with a feasible flow preloaded using change_edge().
    // Does not require any particular source or sink.
    void minimize_circulation() {
        detail::MinCostCirculation<Cap,Cost> opt(n_);
        std::vector<int> ids;
        ids.reserve(es_.size());
        for (const auto &e:es_) {
            ids.push_back(opt.add_edge(e.from,e.to,
                detail::checked_cap<Cap>((Wide)e.cap-e.flow),e.flow,e.cost));
        }
        opt.optimize();
        for (int i=0;i<(int)es_.size();i++)
            es_[i].flow = detail::checked_cap<Cap>(
                (Wide)es_[i].cap-opt.arcs[ids[i]].cap);
    }
    // ACL-like: returns newly added s-t flow and change in total cost.
    // Unlike ACL, permits negative costs/cycles; even zero added flow may
    // alter the cost via circulations.
    std::pair<Cap,Cost> flow(int s,int t) {
        return flow(s,t,std::numeric_limits<Cap>::max());
    }
    std::pair<Cap,Cost> flow(int s,int t,Cap limit) {
        check_vertex(s);check_vertex(t);
        if (s==t || limit<0) throw std::invalid_argument("invalid s/t/limit");
        Wide before = wide_cost();
        flow_core::mf_graph<Cap> g(n_);
        for(const auto &e:es_) {
            int id = g.add_edge(e.from,e.to,e.cap);
            g.change_edge(id,e.cap,e.flow);
        }
        Cap delta=g.flow(s,t,limit);
        for(int i=0;i<(int)es_.size();++i) es_[i].flow=g.get_edge(i).flow;
        minimize_circulation();
        Cost change=detail::checked_cost<Cost>(wide_cost()-before);
        return {delta,change};
    }
    Cost cost() const { return detail::checked_cost<Cost>(wide_cost()); }
private:
    int n_;
    std::vector<edge> es_;
    void check_vertex(int v) const {
        if (v<0 || v>=n_) throw std::out_of_range("vertex index");
    }
    Wide wide_cost() const {
        Wide c=0;
        for(const auto &e:es_) c+=(Wide)e.flow*e.cost;
        return c;
    }
};
} // namespace flow_core
