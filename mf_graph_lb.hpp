#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/mf_graph_lb.md
// Maximum flow / feasible circulation with arbitrary signed lower bounds.
// C++17 (GNU extension __int128 for checked arithmetic).
// All methods that solve a flow problem start from scratch.
#include "mf_graph.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

// Lower-bound adapter over flow_core::mf_graph.
namespace lb_flow_detail {
using Wide = flow_core::detail::Wide;
using flow_core::detail::checked_cap;
} // namespace lb_flow_detail

template<class Cap> class mf_graph_lb {
    static_assert(std::is_integral<Cap>::value && std::is_signed<Cap>::value,
                  "mf_graph_lb: Cap must be signed integer");
    using Wide = lb_flow_detail::Wide;
public:
    struct edge {int from, to; Cap cap, flow, lower;};
    explicit mf_graph_lb(int n) : n_(n), supply_(n, 0) {
        if (n < 0) throw std::invalid_argument("negative number of vertices");
    }
    int add_edge(int from, int to, Cap cap) {
        return add_edge(from, to, Cap(0), cap);
    }
    int add_edge(int from, int to, Cap lower, Cap upper) {
        check_vertex(from); check_vertex(to);
        if (lower > upper) throw std::invalid_argument("lower exceeds upper");
        lb_flow_detail::checked_cap<Cap>((Wide)upper - lower);
        int id = (int)es_.size();
        es_.push_back({from, to, upper, lower, lower});
        solved_ = false;
        return id;
    }
    // b_v = outgoing flow - incoming flow. Both signs allowed.
    void add_supply(int v, Cap b) {
        check_vertex(v);
        supply_[v] += (Wide)b;
        solved_ = false;
    }
    // Feasible circulation/b-flow with all vertices' supplies enforced.
    bool feasible() {
        auto candidate = find_feasible(false, -1, -1);
        return accept(candidate);
    }
    // Signed maximum s->t value. The limit bounds the FINAL value, not augmentation.
    std::optional<Cap> flow(int s, int t) { return solve_st(s, t, 0, false, false); }
    std::optional<Cap> flow(int s, int t, Cap flow_limit) {
        return solve_st(s, t, flow_limit, true, false);
    }
    std::optional<Cap> min_flow(int s, int t) { return solve_st(s, t, 0, false, true); }
    edge get_edge(int i) const {
        if (i < 0 || i >= (int)es_.size()) throw std::out_of_range("edge index");
        return es_[i];
    }
    std::vector<edge> edges() const { return es_; }
    bool has_solution() const { return solved_; }
private:
    int n_;
    std::vector<edge> es_;
    std::vector<Wide> supply_;
    bool solved_ = false;
    void check_vertex(int v) const {
        if (v < 0 || v >= n_) throw std::out_of_range("vertex index");
    }
    struct Candidate { bool ok = false; std::vector<Cap> flow; };
    Candidate find_feasible(bool st, int s, int t) const {
        using lb_flow_detail::checked_cap;
        int SS = n_, TT = n_ + 1;
        flow_core::mf_graph<Cap> g(n_ + 2);
        std::vector<int> eids;
        eids.reserve(es_.size());
        std::vector<Wide> demand = supply_;
        for (const auto &e : es_) {
            eids.push_back(g.add_edge(e.from, e.to,
                                      checked_cap<Cap>((Wide)e.cap - e.lower)));
            demand[e.from] -= (Wide)e.lower;
            demand[e.to] += (Wide)e.lower;
        }
        if (st) {
            // Both directions are essential when feasible s-t values can be negative.
            Cap infinity = std::numeric_limits<Cap>::max();
            g.add_edge(t, s, infinity);
            g.add_edge(s, t, infinity);
        }
        Wide total_pos = 0, total_neg = 0;
        for (int v = 0; v < n_; v++) {
            if (demand[v] > 0) {
                g.add_edge(SS, v, checked_cap<Cap>(demand[v]));
                total_pos += demand[v];
            } else if (demand[v] < 0) {
                g.add_edge(v, TT, checked_cap<Cap>(-demand[v]));
                total_neg -= demand[v];
            }
        }
        if (total_pos != total_neg) return {};
        Cap need = checked_cap<Cap>(total_pos);
        if (g.flow(SS, TT, need) != need) return {};
        Candidate out;
        out.ok = true;
        out.flow.reserve(es_.size());
        for (int i = 0; i < (int)es_.size(); ++i) {
            Wide f = (Wide)es_[i].lower + g.get_edge(eids[i]).flow;
            out.flow.push_back(checked_cap<Cap>(f));
        }
        return out;
    }
    bool accept(const Candidate &cand) {
        solved_ = cand.ok;
        if (cand.ok) for (int i = 0; i < (int)es_.size(); i++) es_[i].flow = cand.flow[i];
        else for (auto &e : es_) e.flow = e.lower;
        return cand.ok;
    }
    std::optional<Cap> solve_st(int s, int t, Cap lim, bool limited, bool minimize) {
        check_vertex(s); check_vertex(t);
        if (s == t) throw std::invalid_argument("s and t must differ");
        auto cand = find_feasible(true, s, t);
        if (!cand.ok) { accept(cand); return std::nullopt; }
        auto net_at_s = [&]() -> Wide {
            Wide val = -supply_[s];
            for (int i = 0; i < (int)es_.size(); ++i) {
                if (es_[i].from == s) val += (Wide)cand.flow[i];
                if (es_[i].to == s) val -= (Wide)cand.flow[i];
            }
            return val;
        };
        Wide f = net_at_s();
        flow_core::mf_graph<Cap> g(n_);
        std::vector<int> ids;
        ids.reserve(es_.size());
        for (int i = 0; i < (int)es_.size(); ++i) {
            auto &e = es_[i];
            ids.push_back(g.add_residual_edge(e.from, e.to,
                lb_flow_detail::checked_cap<Cap>((Wide)e.cap - cand.flow[i]),
                lb_flow_detail::checked_cap<Cap>((Wide)cand.flow[i] - e.lower)));
        }
        auto send = [&](int u, int v, Wide goal) -> Wide {
            Wide sent = 0;
            while (sent < goal) {
                Cap quota = lb_flow_detail::checked_cap<Cap>(
                    std::min(goal - sent, (Wide)std::numeric_limits<Cap>::max()));
                Cap x = g.flow(u, v, quota);
                sent += (Wide)x;
                if (x < quota) break;
            }
            return sent;
        };
        Wide maxcap = std::numeric_limits<Cap>::max();
        if (minimize) {
            f -= send(t, s, maxcap * 2 + 1);
        } else if (limited && f > (Wide)lim) {
            Wide want = f - (Wide)lim;
            if (send(t, s, want) != want) {accept({});return std::nullopt;}
            f = lim;
        } else {
            Wide goal = limited ? (Wide)lim - f : maxcap * 2 + 1;
            f += send(s, t, goal);
        }
        Cap value = lb_flow_detail::checked_cap<Cap>(f);
        for (int i = 0; i < (int)es_.size(); ++i) {
            cand.flow[i] = lb_flow_detail::checked_cap<Cap>(
                (Wide)es_[i].lower + g.get_edge(ids[i]).flow);
        }
        accept(cand);
        return value;
    }
};
