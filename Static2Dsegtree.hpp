#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/Static2Dsegtree.md
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

// Coordinate-registered 2D segment tree for a commutative monoid.
template<class S, S (*op)(S,S), S (*e)(), class Coord=long long>
struct Static2DSegTree {
private:
    struct Node { std::size_t off=0; int len=0; int block=0; };
    struct Block { unsigned long long l=0,r=0; int pl=0,pr=0; };
    struct Link { int parent, sibling; };
    int n=1;
    std::vector<Coord> xs, ys, leaf_ys;
    std::vector<Node> tr;
    std::vector<Link> links;
    std::vector<Block> blocks;
    std::vector<S> d;

    int x_rank(Coord x) const {return int(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());}
    int y_rank(Coord y) const {return int(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());}
    int point_rank(int k,Coord y) const {
        auto nd=tr[k]; if(!nd.len)return -1;
        auto first=leaf_ys.begin()+nd.off,last=first+nd.len;
        auto it=std::lower_bound(first,last,y);
        return it!=last && *it==y ? int(it-first) : -1;
    }
    S leaf(int k,int y) const {auto nd=tr[k];return d[2*nd.off+nd.len+y];}
    void inner_set(Node nd,int y,S val) {
        auto off=2*nd.off; int i=y+nd.len; d[off+i]=val;
        while(i>>=1) d[off+i]=op(d[off+2*i],d[off+2*i+1]);
    }
    void inner_add(Node nd,int y,S val) {
        auto off=2*nd.off;
        for(int i=y+nd.len;i;i>>=1) d[off+i]=op(d[off+i],val);
    }
    static int pop(unsigned long long x) {return __builtin_popcountll(x);}
    std::pair<int,int> child_rank(Node nd,int i) const {
        const auto &b=blocks[nd.block+(i>>6)];
        auto mask=(1ULL<<(i&63))-1;
        return {b.pl+pop(b.l&mask),b.pr+pop(b.r&mask)};
    }
    S inner_range(int k,int l,int r) const {
        auto nd=tr[k]; if(l==r)return e();auto off=2*nd.off;
        if(l==0&&r==nd.len)return d[off+1];
        S ans=e();for(l+=nd.len,r+=nd.len;l<r;l>>=1,r>>=1){if(l&1)ans=op(ans,d[off+l++]);if(r&1)ans=op(ans,d[off+--r]);}return ans;
    }
    S query(int k,int l,int r,int a,int b,int yl,int yr)const{
        if(yl==yr)return e();
        if(a<=l&&r<=b)return inner_range(k,yl,yr);
        auto nd=tr[k];auto [ll,lr]=child_rank(nd,yl);auto [rl,rr]=child_rank(nd,yr);
        int mid=l+(r-l)/2;
        if(b<=mid)return query(2*k,l,mid,a,b,ll,rl);
        if(a>=mid)return query(2*k+1,mid,r,a,b,lr,rr);
        return op(query(2*k,l,mid,a,b,ll,rl),query(2*k+1,mid,r,a,b,lr,rr));
    }
    template<bool Add> void update(Coord x,Coord y,S val) {
        int xi=x_rank(x); assert(xi<(int)xs.size() && xs[xi]==x);
        if(xi==(int)xs.size() || xs[xi]!=x)return;
        int k=xi+n,j=point_rank(k,y); assert(j>=0); if(j<0)return;
        for(;;) {
            auto nd=tr[k];
            if constexpr(Add)inner_add(nd,j,val);else inner_set(nd,j,val);
            if(k==1)break;
            auto link=links[nd.off+j];
            if constexpr(!Add)if(link.sibling>=0)val=op(val,leaf(k^1,link.sibling));
            j=link.parent;k>>=1;
        }
    }
public:
    Static2DSegTree(std::vector<std::pair<Coord,Coord>> pts) {
        std::sort(pts.begin(),pts.end());
        pts.erase(std::unique(pts.begin(),pts.end()),pts.end());
        for(auto& p:pts)if(xs.empty()||xs.back()!=p.first)xs.push_back(p.first);
        while(n<(int)xs.size())n*=2;
        tr.resize(2*n);
        int levels=1;for(int k=n;k>1;k>>=1)++levels;
        std::vector<Coord> ranks;
        ranks.reserve(pts.size()*std::size_t(levels));
        leaf_ys.reserve(pts.size());
        int k=n-1;
        for(std::size_t i=0;i<pts.size();++i){
            if(i==0 || pts[i-1].first!=pts[i].first){++k;tr[k].off=ranks.size();}
            ranks.push_back(pts[i].second);leaf_ys.push_back(pts[i].second);++tr[k].len;
        }
        links.resize(ranks.size());
        for(k=n-1;k>0;--k){
            auto a=tr[2*k],b=tr[2*k+1];
            tr[k].off=ranks.size();tr[k].block=int(blocks.size());int i=0,j=0,t=0;
            while(i<a.len||j<b.len){
                if(!(t&63))blocks.push_back({0,0,i,j});
                auto &bl=blocks.back();auto bit=1ULL<<(t&63);
                if(j==b.len || (i<a.len && ranks[a.off+i]<ranks[b.off+j])){
                    bl.l|=bit;links[a.off+i]={t,-1};ranks.push_back(ranks[a.off+i]);++i;
                }else if(i==a.len || ranks[b.off+j]<ranks[a.off+i]){
                    bl.r|=bit;links[b.off+j]={t,-1};ranks.push_back(ranks[b.off+j]);++j;
                }else{
                    bl.l|=bit;bl.r|=bit;links[a.off+i]={t,j};links[b.off+j]={t,i};ranks.push_back(ranks[a.off+i]);++i;++j;
                }
                ++t;
            }
            if(!(t&63))blocks.push_back({0,0,i,j});
            tr[k].len=t;
            if(k>1)links.resize(ranks.size());
        }
        auto total=ranks.size();
        ys.assign(ranks.begin()+tr[1].off,ranks.begin()+tr[1].off+tr[1].len);
        std::vector<Coord>().swap(ranks);
        d.assign(2*total,e());
    }
    void set(Coord x,Coord y,S val){update<false>(x,y,val);}
    void add(Coord x,Coord y,S val){update<true>(x,y,val);}
    S get(Coord x,Coord y) const {
        int xi=x_rank(x);if(xi==(int)xs.size()||xs[xi]!=x)return e();
        int k=xi+n,j=point_rank(k,y);return j<0?e():leaf(k,j);
    }
    S prod(Coord min_x,Coord max_x,Coord min_y,Coord max_y) const {
        if(min_x>=max_x||min_y>=max_y)return e();
        int l=x_rank(min_x)+n,r=x_rank(max_x)+n;if(l==r)return e();
        int a=y_rank(min_y),b=y_rank(max_y);if(a==b)return e();
        return query(1,0,n,l-n,r-n,a,b);
    }
};
