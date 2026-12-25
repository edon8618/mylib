#include "../fast_hashmap.hpp"
#include <cassert>
#include <memory>

struct CountingHash {
    int salt = 0;
    int* calls = nullptr;
    std::size_t operator()(int x) const {
        if(calls) ++*calls;
        return static_cast<std::size_t>(x + salt);
    }
};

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
    check_capacity<FastHashMap<int,int,CountingHash>>();
    check_capacity<FastHashMapDistance<int,int,CountingHash>>();
    check_capacity<FastHashMapCompact<int,int,CountingHash>>();
    check_lifetime<FastHashMap<int,std::shared_ptr<int>>>();
    check_lifetime<FastHashMapDistance<int,std::shared_ptr<int>>>();
    check_lifetime<FastHashMapCompact<int,std::shared_ptr<int>>>();
}
