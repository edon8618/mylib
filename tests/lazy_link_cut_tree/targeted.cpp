#include <bits/stdc++.h>
#include "../../LazyLinkCutTree.hpp"
using namespace std;
const long long P=998244353;
struct S{long long sum,nv,ne;bool operator==(const S&)const=default;};
struct F{long long av,bv,ae,be;}; // deliberately no equality operator
S op(S x,S y){return {(x.sum+y.sum)%P,x.nv+y.nv,x.ne+y.ne};} S e(){return {0,0,0};}
// Independent affine updates need separate vertex/edge sums in the aggregate.
// Here both scales are equal; offsets may independently target vertices/edges.
S mapping(F f,S x){assert(f.av==f.ae);return {(f.av*x.sum+f.bv*x.nv+f.be*x.ne)%P,x.nv,x.ne};}
F comp(F f,F g){return {f.av*g.av%P,(f.av*g.bv+f.bv)%P,f.ae*g.ae%P,(f.ae*g.be+f.be)%P};}
F id(){return {1,0,1,0};}
int main(){
 mt19937 rng(79);const int n=40;LazyLinkCutTree<S,op,e,F,mapping,comp,id> t(n);
 vector<S> v(n),a(n-1),b(n-1);vector<int> ids(n-1);
 for(int i=0;i<n;i++)t.set(i,v[i]={i,1,0});
 for(int i=0;i<n-1;i++)ids[i]=t.link_edge(i,i+1,a[i]={i+2,0,1},b[i]={i+5,0,1});
 for(int z=0;z<100000;z++){
  int l=rng()%n,r=rng()%n; if(l>r)swap(l,r);
  int kind=rng()%6;
  if(kind<3){long long scale=rng()%3;F f{scale,(long long)(rng()%100),scale,(long long)(rng()%100)};
   if(kind==0){f.av=f.ae=1;f.be=0;}if(kind==1){f.av=f.ae=1;f.bv=0;}
   t.apply(l,r,f);for(int i=l;i<=r;i++)v[i]=mapping(f,v[i]);for(int i=l;i<r;i++){a[i]=mapping(f,a[i]);b[i]=mapping(f,b[i]);}
  }else if(kind==3){t.set(l,v[l]={(long long)(rng()%100),1,0});}
  else if(kind==4){int i=rng()%(n-1);a[i]={(long long)(rng()%100),0,1};b[i]={(long long)(rng()%100),0,1};t.set_edge(i+1,i,b[i],a[i]);}
  else {int i=rng()%(n-1);t.cut_edge(ids[i]);assert(!t.try_prod(0,n-1));ids[i]=t.link_edge(i,i+1,a[i],b[i]);}
  S f=v[l],g=v[r];for(int i=l;i<r;i++)f=op(op(f,a[i]),v[i+1]);for(int i=r-1;i>=l;i--)g=op(op(g,b[i]),v[i]);
  assert(t.prod(l,r)==f);assert(t.prod(r,l)==g);
 }
 cout<<"PASS 100000 targeted updates; affine action composition; F without equality\n";
}
