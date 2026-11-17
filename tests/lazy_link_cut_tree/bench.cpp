#include <bits/stdc++.h>
#include <sys/resource.h>
using namespace std;
#ifdef OLD
#include "old_LazyLinkCutTree.hpp"
#else
#include "../../LazyLinkCutTree.hpp"
#endif
struct S{long long sum,len;};using F=long long;
S op(S x,S y){return {x.sum+y.sum,x.len+y.len};}S e(){return {0,0};}
S mapping(F f,S x){return {x.sum+f*x.len,x.len};}F comp(F f,F g){return f+g;}F id(){return 0;}
int main(int argc,char**argv){
 int n=atoi(argv[1]),mode=atoi(argv[2]);mt19937 rng(321);vector<int> p(n);
 for(int i=1;i<n;i++)p[i]=mode==1?i-1:rng()%i;
 auto start=clock();LazyLinkCutTree<S,op,e,F,mapping,comp,id> t(n);
 for(int i=0;i<n;i++)t.set(i,{i%100,1});
 for(int i=1;i<n;i++){
#ifndef OLD
 if(mode==3){t.link_edge(p[i],i,{i%7,1},{i%13,1});continue;}
#endif
 t.link(p[i],i);
 }
 auto built=clock();long long checksum=0;
 for(int i=0;i<n;i++){
  int u=rng()%n,v=rng()%n;
  if(mode==2&&i%8==0){int x=1+rng()%(n-1);t.cut(x,p[x]);t.link(p[x],x);}
  else if(i%4==0)t.set(u,{i%100,1});
  else if(i%2==0)t.apply(u,v,i%7-3);
  else{
#ifdef OLD
   t.split(u,v);checksum^=t.get_prod(v).sum;
#else
   checksum^=t.prod(u,v).sum;
#endif
  }
 }
 auto done=clock();rusage r{};getrusage(RUSAGE_SELF,&r);
 cout<<double(built-start)/CLOCKS_PER_SEC<<','<<double(done-built)/CLOCKS_PER_SEC<<','<<r.ru_maxrss<<','<<checksum<<'\n';
}
