#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/mcf_graph_lb.md
// Minimum-cost b-flow / s-t flow with signed lower bounds and negative costs.
// Supports negative-cost cycles via integral epsilon cost-scaling push-relabel.
// C++17 (GNU __int128 extension). Each solve starts from scratch.
#include "mf_graph_lb.hpp"
#include "mcf_graph.hpp"
#include <deque>

template<class Cap, class Cost> class mcf_graph_lb {
    static_assert(std::is_integral<Cap>::value && std::is_signed<Cap>::value,
                  "mcf_graph_lb: Cap must be signed integer");
    static_assert(std::is_integral<Cost>::value && std::is_signed<Cost>::value,
                  "mcf_graph_lb: Cost must be signed integer");
    using Wide = lb_flow_detail::Wide;
public:
    struct edge {int from, to; Cap cap, flow; Cost cost; Cap lower;};
    explicit mcf_graph_lb(int n) : n_(n), supply_(n, 0) {
        if (n < 0) throw std::invalid_argument("negative number of vertices");
    }
    int add_edge(int from, int to, Cap cap, Cost cost) {
        return add_edge(from, to, Cap(0), cap, cost);
    }
    int add_edge(int from, int to, Cap lower, Cap upper, Cost cost) {
        check_vertex(from); check_vertex(to);
        if (lower > upper) throw std::invalid_argument("lower exceeds upper");
        lb_flow_detail::checked_cap<Cap>((Wide)upper - lower);
        int id = (int)es_.size();
        es_.push_back({from, to, upper, lower, cost, lower});
        solved_ = false;
        return id;
    }
    void add_supply(int v, Cap b) {
        check_vertex(v);
        supply_[v] += (Wide)b;
        solved_ = false;
    }
    // Min-cost feasible circulation subject to all supplies.
    std::optional<Cost> flow() { return solve_exact(false, 0, 0, Cap(0)); }
    // Lexicographically maximize signed s-t value, then minimize total cost.
    std::optional<std::pair<Cap, Cost>> flow(int s, int t) {
        return solve_st(s, t, 0, false);
    }
    std::optional<std::pair<Cap, Cost>> flow(int s, int t, Cap flow_limit) {
        return solve_st(s, t, flow_limit, true);
    }
    // Min-cost flow with exactly the specified signed s-t value.
    std::optional<Cost> flow_exact(int s, int t, Cap target) {
        check_vertex(s); check_vertex(t);
        if (s == t) throw std::invalid_argument("s and t must differ");
        return solve_exact(true, s, t, target);
    }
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
    std::optional<Cost> solve_exact(bool st, int s, int t, Cap target) {
        mf_graph_lb<Cap> base(n_);
        for (const auto &e : es_) base.add_edge(e.from, e.to, e.lower, e.cap);
        for (int v = 0; v < n_; ++v) {
            Wide b = supply_[v];
            if (st && v == s) b += (Wide)target;
            if (st && v == t) b -= (Wide)target;
            // Pass any wide supply using increments fitting into Cap.
            while (b != 0) {
                Wide x = std::max((Wide)std::numeric_limits<Cap>::min(),
                                  std::min(b, (Wide)std::numeric_limits<Cap>::max()));
                base.add_supply(v, (Cap)x);
                b -= x;
            }
        }
        if (!base.feasible()) {
            solved_ = false;
            for (auto &e : es_) e.flow = e.lower;
            return std::nullopt;
        }
        std::vector<Cap> initial;
        initial.reserve(es_.size());
        for (const auto &e : base.edges()) initial.push_back(e.flow);
        return optimize_from(initial);
    }
    // Optimize on the same feasible flow without solving feasibility twice.
    Cost optimize_from(const std::vector<Cap>& initial) {
        flow_core::mcf_graph<Cap, Cost> opt(n_);
        for (int i = 0; i < (int)es_.size(); i++) {
            const auto &e = es_[i];
            Cap span = lb_flow_detail::checked_cap<Cap>((Wide)e.cap - e.lower);
            Cap initial_excess = lb_flow_detail::checked_cap<Cap>((Wide)initial[i] - e.lower);
            int id=opt.add_edge(e.from,e.to,span,e.cost);
            opt.change_edge(id,span,initial_excess);
        }
        opt.minimize_circulation();
        Wide cost = 0;
        std::vector<Cap> result;
        result.reserve(es_.size());
        for (int i = 0; i < (int)es_.size(); ++i) {
            const auto &e = es_[i];
            Cap f = lb_flow_detail::checked_cap<Cap>(
                (Wide)e.lower + opt.get_edge(i).flow);
            result.push_back(f);
            cost += (Wide)f * e.cost;
        }
        Cost checked = flow_core::detail::checked_cost<Cost>(cost);
        for (int i = 0; i < (int)es_.size(); ++i) es_[i].flow = result[i];
        solved_ = true;
        return checked;
    }
    std::optional<std::pair<Cap, Cost>> solve_st(int s, int t, Cap limit, bool limited) {
        check_vertex(s); check_vertex(t);
        if (s == t) throw std::invalid_argument("s and t must differ");
        mf_graph_lb<Cap> base(n_);
        for (const auto &e : es_) base.add_edge(e.from, e.to, e.lower, e.cap);
        for (int v = 0; v < n_; ++v) {
            Wide b = supply_[v];
            while (b != 0) {
                Wide x = std::max((Wide)std::numeric_limits<Cap>::min(),
                                  std::min(b, (Wide)std::numeric_limits<Cap>::max()));
                base.add_supply(v, (Cap)x);
                b -= x;
            }
        }
        std::optional<Cap> value = limited ? base.flow(s, t, limit) : base.flow(s, t);
        if (!value) {
            solved_ = false;
            for (auto &e : es_) e.flow = e.lower;
            return std::nullopt;
        }
        std::vector<Cap> initial;
        initial.reserve(es_.size());
        for (const auto &e : base.edges()) initial.push_back(e.flow);
        Cost cost = optimize_from(initial);
        return std::make_pair(*value, cost);
    }
};
