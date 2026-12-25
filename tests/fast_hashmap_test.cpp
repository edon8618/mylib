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

int main(){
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
