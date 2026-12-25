#include "../fast_hashmap.hpp"
#include <cassert>
#include <memory>
#include <type_traits>

struct CountingHash {
    int salt = 0;
    int* calls = nullptr;
    std::size_t operator()(int x) const {
        if(calls) ++*calls;
        return static_cast<std::size_t>(x + salt);
    }
};

template<class Map>
void check_get(){
    Map m;
    const Map& cm=m;
    static_assert(std::is_same_v<decltype(cm.get(1,-1)),int>);
    assert(cm.get(1)==0 && cm.get(1,-1)==-1 && m.empty());
    m[1]=0;
    m[9]=42;
    assert(cm.get(1,-1)==0 && cm.get(9)==42);
    assert(cm.get(17,7)==7 && m.size()==2);
    m.erase(1);
    assert(cm.get(1,-1)==-1 && cm.get(9,-1)==42);
    m.clear();
    assert(cm.get(9,-1)==-1 && m.empty());
    m.reset();
    assert(cm.get(9)==0 && m.empty());
}

template<class Map>
void check_capacity(){
    int calls = 0;
    Map m(64, CountingHash{17, &calls});
    auto insert_batch = [&](){
        calls = 0;
        for(int i=0;i<64;++i) m[i]=i;
        return calls;
    };
    int reserved = insert_batch();
    m.clear();
    m.clear();
    assert(m.empty() && m.begin()==m.end());
    // Reusing the reserved table needs no rehash. Starting fresh does.
    int reused = insert_batch();
    assert(reused==reserved);
    m.reset();
    m.reset();
    assert(m.empty() && m.begin()==m.end());
    assert(m.hash_function().salt==17);
    int fresh = insert_batch();
    assert(fresh>reserved);
    for(int i=0;i<64;++i) assert(m.at(i)==i);
}

template<class Map>
void check_lifetime(){
    auto token = std::make_shared<int>(1);
    {
        Map m;
        m.reset();
        for(int i=0;i<1000;++i) m.emplace(i,token);
        for(int i=0;i<500;++i) m.erase(i);
        assert(token.use_count()==501);
        m.clear();
        assert(token.use_count()==1);
        m.emplace(4,token);
        m.reset();
        assert(token.use_count()==1 && !m.contains(4));
        m.emplace(5,token);
        Map copy=m;
        m.reset();
        assert(token.use_count()==2 && copy.at(5)==token);
    }
    assert(token.use_count()==1);
}

template<class Map>
void check_storage(){
    for(int n:{0,1,2,5,49})for(int k:{0,1,2,5,49}){
        Map a(0,CountingHash{7}), b(0,CountingHash{13});
        for(int i=0;i<n;++i)a[i*128]=i;
        for(int i=0;i<k;++i)b[i*128]=-i-1;
        auto check=[](const Map& m,int count,int sign,int salt){
            assert(m.hash_function().salt==salt);
            assert(m.size()==static_cast<std::size_t>(count));
            int seen=0;
            for(const auto& [x,y]:m){
                assert(x%128==0 && x/128<count);
                assert(y==(sign==1?x/128:-x/128-1));
                ++seen;
            }
            assert(seen==count);
            for(int i=0;i<count;++i)assert(m.at(i*128)==(sign==1?i:-i-1));
        };
        swap(a,b);
        check(a,k,-1,13);
        check(b,n,1,7);
        Map copy(a);
        Map moved(std::move(b));
        a.reset();
        check(copy,k,-1,13);
        check(moved,n,1,7);
        b=copy;
        a=std::move(moved);
        check(a,n,1,7);
        check(b,k,-1,13);
        b.swap(b);
        check(b,k,-1,13);
    }
    Map m;
    m[1]=42;
    m.try_emplace(2,m.at(1)); // The argument may refer to inline storage.
    assert(m.at(1)==42 && m.at(2)==42);
    m.reset();
    m[3]=4;
    m.erase(m.begin());
    assert(m.empty() && !m.contains(3));
    m[5]=6;
    m.reserve(4096);
    assert(m.begin()->second==6);
    m.clear();
    assert(m.begin()==m.end());
}

struct alignas(64) Wide {
    int x;
};

void check_alignment(){
    FastHashMap<int,Wide> m;
    for(int i=0;i<1000;++i)m[i].x=i;
    for(const auto& [k,v]:m){
        assert(reinterpret_cast<std::uintptr_t>(&v)%alignof(Wide)==0);
        assert(v.x==k);
    }
    m.reset();
}

int main(){
    check_storage<FastHashMap<int,int,CountingHash>>();
    check_storage<FastHashMapCompact<int,int,CountingHash>>();
    check_storage<FastHashMapDistance<int,int,CountingHash>>();
    check_storage<FastDirectHashMap<int,int,CountingHash,false,75,false,true>>();
    check_alignment();
    check_get<FastHashMap<int,int,CountingHash>>();
    check_get<FastHashMapDistance<int,int,CountingHash>>();
    check_get<FastHashMapCompact<int,int,CountingHash>>();
    struct Value {
        int x;
        explicit Value(int x):x(x){}
    };
    FastHashMap<int,Value> m;
    m.try_emplace(1,42);
    auto v=m.get(1,Value(-1));
    m.reset();
    assert(v.x==42 && m.get(1,Value(-1)).x==-1);
    check_capacity<FastHashMap<int,int,CountingHash>>();
    check_capacity<FastHashMapDistance<int,int,CountingHash>>();
    check_capacity<FastHashMapCompact<int,int,CountingHash>>();
    check_lifetime<FastHashMap<int,std::shared_ptr<int>>>();
    check_lifetime<FastHashMapDistance<int,std::shared_ptr<int>>>();
    check_lifetime<FastHashMapCompact<int,std::shared_ptr<int>>>();
}
