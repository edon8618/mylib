#pragma once
// https://github.com/edon8618/mylib/blob/main/docs/fast_hashmap.md
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <optional>
#include <memory>
#include <new>
#if defined(__SSE2__)
#include <emmintrin.h>
#endif
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

// C++17. Competitive-programming subset of std::unordered_map.
// Successful insertion/erase and reserve may invalidate references/iterators.
// Copyable keys required (relocation uses pair<const Key,T>).
// Traversal is O(bucket capacity).
// swap invalidates iterators (they store their owning container).
#ifndef FAST_HASHMAP_USE_PREVIOUS_HASH
namespace cp_hash_detail {
inline uint64_t mix(uint64_t x) noexcept {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
inline uint64_t seed() noexcept {
#ifdef HASHMAP_SEED
    return static_cast<uint64_t>(HASHMAP_SEED);
#else
    static const uint64_t s = static_cast<uint64_t>(
        std::chrono::steady_clock::now().time_since_epoch().count());
    return s;
#endif
}
template<class K> struct raw_hash {
    uint64_t operator()(const K& k) const {
        if constexpr (std::is_integral_v<K> || std::is_enum_v<K>) return static_cast<uint64_t>(k);
        else return static_cast<uint64_t>(std::hash<K>{}(k));
    }
};
template<class A, class B> struct raw_hash<std::pair<A,B>> {
    uint64_t operator()(const std::pair<A,B>& k) const {
        return mix(raw_hash<A>{}(k.first) + seed()) ^ mix(raw_hash<B>{}(k.second) + 0x243f6a8885a308d3ULL);
    }
};
template<class A, std::size_t N> struct raw_hash<std::array<A,N>> {
    uint64_t operator()(const std::array<A,N>& k) const {
        uint64_t h = seed();
        for (const auto& x : k) h = mix(h ^ raw_hash<A>{}(x));
        return h;
    }
};
template<class A, class Alloc> struct raw_hash<std::vector<A,Alloc>> {
    uint64_t operator()(const std::vector<A,Alloc>& k) const {
        uint64_t h = mix(seed() ^ static_cast<uint64_t>(k.size()));
        for (const auto& x : k) h = mix(h ^ raw_hash<A>{}(x));
        return h;
    }
};
template<class... A> struct raw_hash<std::tuple<A...>> {
    uint64_t operator()(const std::tuple<A...>& k) const {
        uint64_t h = seed();
        std::apply([&](const auto&... x) { ((h = mix(h ^ raw_hash<std::decay_t<decltype(x)>>{}(x))), ...); }, k);
        return h;
    }
};
} // namespace cp_hash_detail

template<class K> struct HashMapDefaultHash {
    size_t operator()(const K& k) const {
        return static_cast<size_t>(cp_hash_detail::mix(cp_hash_detail::raw_hash<K>{}(k) + cp_hash_detail::seed()));
    }
};
inline uint64_t hashmap_seed() noexcept { return cp_hash_detail::seed(); }


#endif
// Control metadata is separate from values. Distance=true: distance + 1
// (Compact=true saturates at 255; exact distance is recovered on erase).
// Distance=false: 7-bit fingerprint + 1; Group=true enables SSE2 probing.
// Load is the maximum live-element percentage. Insertion/erase may invalidate all handles.
// erase(it) does not guarantee a once-only traversal. Key must be copyable;
// relocation assumes no throwing moves/copies during erase (contest use).
template<class Key,class T,class Hash=HashMapDefaultHash<Key>,bool Distance=true,int Load=50,bool Compact=false,bool Group=false>
class FastDirectHashMap {
public:
    using key_type=Key; using mapped_type=T; using value_type=std::pair<const Key,T>;
    using size_type=size_t; using difference_type=std::ptrdiff_t; using hasher=Hash;
    using reference=value_type&; using const_reference=const value_type&;
private:
    static_assert(Load>0 && Load<100);
    using Ctrl=std::conditional_t<Distance && !Compact,uint32_t,uint8_t>;
    static constexpr size_t nil=std::numeric_limits<size_t>::max();
    union Slot { value_type value; Slot() noexcept {} ~Slot() {} };
    // A singleton needs neither a hash table nor a heap allocation.
    // Restrict it to small, trivial pairs so swapping stays cheap and nonthrowing.
    static constexpr size_t local_n=std::is_trivially_copy_constructible_v<value_type> &&
        std::is_trivially_destructible_v<value_type> && sizeof(Slot)<=16 ? 1 : 0;
    struct Storage {
        std::array<Ctrl,local_n> local_ctrl;
        std::array<Slot,local_n> local_slots;
        Ctrl* ctrl;
        Slot* slots;
        static constexpr bool over_aligned=alignof(Slot)>__STDCPP_DEFAULT_NEW_ALIGNMENT__;
        size_t cap;
        Storage(){init_local();}
        void init_local(){
            local_ctrl.fill(0);
            ctrl=local_ctrl.data();slots=local_slots.data();cap=local_n;
        }
        explicit Storage(size_t c){
            if(c<=local_n){init_local();return;}
            // One allocation for both arrays. Heap capacities are multiples of
            // eight, so even an array of byte-sized slots ends on a Ctrl boundary.
            static_assert(alignof(Ctrl)<=8);
            if(c>std::numeric_limits<size_t>::max()/(sizeof(Slot)+sizeof(Ctrl)))
                throw std::bad_array_new_length();
            size_t bytes=c*(sizeof(Slot)+sizeof(Ctrl));
            unsigned char* raw;
            if constexpr(over_aligned)
                raw=static_cast<unsigned char*>(::operator new(bytes,std::align_val_t(alignof(Slot))));
            else raw=static_cast<unsigned char*>(::operator new(bytes));
            slots=::new(static_cast<void*>(raw)) Slot[c];
            ctrl=::new(static_cast<void*>(raw+c*sizeof(Slot))) Ctrl[c]();
            cap=c;
        }
        Storage(const Storage&)=delete;
        ~Storage(){release();}
        void release(){
            if(cap==local_n)return;
            destroy_values();
            if constexpr(over_aligned)::operator delete(slots,std::align_val_t(alignof(Slot)));
            else ::operator delete(slots);
        }
        void reset(){release();init_local();}
        size_t capacity()const{return cap;}
        template<class... A> void put(size_t i,Ctrl t,A&&... a){
            ::new(static_cast<void*>(std::addressof(slots[i].value))) value_type(std::forward<A>(a)...);
            ctrl[i]=t;
        }
        void destroy(size_t i){slots[i].value.~value_type();ctrl[i]=0;}
        void destroy_values(){
            if constexpr(!std::is_trivially_destructible_v<value_type>)
                for(size_t i=0;i<capacity();++i)if(ctrl[i])slots[i].value.~value_type();
        }
        void clear(){
            destroy_values();
            std::fill_n(ctrl,cap,Ctrl(0));
        }
        // Transfer ownership to empty storage. Inline pointers must stay local.
        void take(Storage& x){
            if constexpr(local_n){
                if(x.cap==local_n){
                    init_local();
                    if(x.ctrl[0])put(0,x.ctrl[0],std::as_const(x.slots[0].value));
                    x.ctrl[0]=0;
                    return;
                }
            }
            ctrl=x.ctrl;slots=x.slots;cap=x.cap;
            x.init_local();
        }
        void swap(Storage& x){
            if(this==&x)return;
            if(!local_n || (cap!=local_n && x.cap!=local_n)){
                std::swap(ctrl,x.ctrl);std::swap(slots,x.slots);std::swap(cap,x.cap);
            }else{
                Storage tmp;tmp.take(*this);take(x);x.take(tmp);
            }
        }
    } table_;
    size_t n_=0; Hash hash_{};
    size_t mask()const{return table_.capacity()-1;}
    static size_t limit_for(size_t c){if constexpr(Load==50)return c/2;else if constexpr(Load==75)return c-c/4;else return c/100*Load+(c%100)*Load/100;}
    size_t limit()const{return table_.capacity()==1 ? 1 : limit_for(table_.capacity());}
    static size_t cap_for(size_t n){
        size_t c=8;
        while(n>limit_for(c)){
            if(c>=size_t(1)<<31)throw std::length_error("FastDirectHashMap capacity");
            c*=2;
        }return c;
    }
    static Ctrl tag_for(size_t h,size_t p,size_t m){
        if constexpr(Distance && Compact) return Ctrl(std::min<size_t>(((p-h)&m)+1,255));
        else if constexpr(Distance) return Ctrl(((p-h)&m)+1);
        else return Ctrl((uint64_t(h)>>57)+1);
    }
    Ctrl tag(size_t h,size_t p)const{return tag_for(h,p,mask());}
    size_t scan(size_t i)const{
        const size_t cap=table_.capacity();
#if defined(__GNUC__) && __BYTE_ORDER__==__ORDER_LITTLE_ENDIAN__
        if constexpr(sizeof(Ctrl)==1){
            if(cap>=8){
                // Each word lies entirely inside ctrl. Ignore bytes before i.
                for(;i<cap;i=(i|size_t(7))+1){
                    uint64_t word;
                    __builtin_memcpy(&word,table_.ctrl+(i & ~size_t(7)),8);
                    word>>=8*(i&7);
                    if(word)return i+__builtin_ctzll(word)/8;
                }
                return nil;
            }
        }
#endif
        for(;i<cap;++i)if(table_.ctrl[i])return i;
        return nil;
    }
    size_t first_index()const{return n_ ? scan(0) : nil;}
    size_t next_index(size_t i)const{return scan(i+1);}
    value_type& value_at(size_t i){return table_.slots[i].value;}
    const value_type& value_at(size_t i)const{return table_.slots[i].value;}
    struct Probe{size_t bucket,index;};
    [[gnu::always_inline]] Probe probe(const Key& k,size_t h)const{
        // The inline slot can be full, so check it before linear probing.
        if constexpr(local_n){
            if(table_.capacity()==1){
                return {0,n_ && value_at(0).first==k ? size_t(0) : nil};
            }
        }
        if constexpr(!local_n){if(table_.capacity()==0)return {nil,nil};}
        size_t m=mask(),p=h&m; Ctrl t=tag(h,p);
#if defined(__SSE2__)
        if constexpr(Group && !Distance){
            // Fast path: first bucket. Then inspect up to 16 control bytes together.
            Ctrl c=table_.ctrl[p];
            if(!c)return {p,nil};
            if(c==t && value_at(p).first==k)return {p,p};
            p=(p+1)&m;
            const __m128i target=_mm_set1_epi8(static_cast<char>(t)), zero=_mm_setzero_si128();
            while(p+16<=table_.capacity()){
                auto x=_mm_loadu_si128(reinterpret_cast<const __m128i*>(table_.ctrl+p));
                unsigned empt=static_cast<unsigned>(_mm_movemask_epi8(_mm_cmpeq_epi8(x,zero)));
                unsigned hit=static_cast<unsigned>(_mm_movemask_epi8(_mm_cmpeq_epi8(x,target)));
                if(empt)hit&=empt^(empt-1); // keep matches through first empty (which cannot match)
                while(hit){unsigned i=__builtin_ctz(hit);if(value_at(p+i).first==k)return {p+i,p+i};hit&=hit-1;}
                if(empt)return {p+static_cast<unsigned>(__builtin_ctz(empt)),nil};
                p=(p+16)&m;
            }
        }
#endif
        for(;;){
            Ctrl c=table_.ctrl[p];
            if(!c)return {p,nil};
            if(c==t && value_at(p).first==k)return {p,p};
            p=(p+1)&m;
            if constexpr(Distance && Compact){if(t!=255)++t;}
            else if constexpr(Distance)++t;
        }
    }
    size_t index_of(const Key& k)const{return probe(k,hash_(k)).index;}
    size_t vacant(size_t h)const{size_t p=h&mask();while(table_.ctrl[p])p=(p+1)&mask();return p;}
    void rebuild(size_t c){
        Storage b(c);size_t m=c-1;
        auto move_one=[&](size_t i){
            auto& v=value_at(i);size_t h=hash_(v.first),p=h&m;
            while(b.ctrl[p])p=(p+1)&m;
            b.put(p,tag_for(h,p,m),std::move_if_noexcept(v));
        };
        size_t i=0;
#if defined(__SSE2__)
        if constexpr(sizeof(Ctrl)==1){
            for(;i+16<=table_.capacity();i+=16){
                auto block=_mm_loadu_si128(reinterpret_cast<const __m128i*>(table_.ctrl+i));
                unsigned live=0xffffu ^ unsigned(_mm_movemask_epi8(_mm_cmpeq_epi8(block,_mm_setzero_si128())));
                for(;live;live&=live-1)move_one(i+__builtin_ctz(live));
            }
        }
#endif
        for(;i<table_.capacity();++i)if(table_.ctrl[i])move_one(i);
        table_.release();table_.take(b);
    }
    template<class K,class... A> void construct(size_t p,size_t h,K&& k,A&&... a){
        table_.put(p,tag(h,p),std::piecewise_construct,std::forward_as_tuple(std::forward<K>(k)),std::forward_as_tuple(std::forward<A>(a)...));++n_;
    }
    void erase_at(size_t p){
        size_t m=mask(),d=p;
        table_.destroy(d);
        for(size_t q=(d+1)&m;table_.ctrl[q];q=(q+1)&m){
            Ctrl c=table_.ctrl[q];size_t gap=(q-d)&m;
            if constexpr(Distance){
                size_t dist=c;
                if constexpr(Compact){if(c==255)dist=((q-hash_(value_at(q).first))&m)+1;}
                if(gap>=dist)continue;
                if constexpr(Compact)table_.put(d,Ctrl(std::min<size_t>(dist-gap,255)),std::move_if_noexcept(value_at(q)));
                else table_.put(d,Ctrl(dist-gap),std::move_if_noexcept(value_at(q)));
            }else{
                size_t home=hash_(value_at(q).first)&m;
                if(gap>((q-home)&m))continue;
                table_.put(d,c,std::move_if_noexcept(value_at(q)));
            }
            table_.destroy(q);d=q;
        }
        --n_;
    }
public:
    template<bool Const> class Iter {
        friend class FastDirectHashMap;
        template<bool> friend class Iter;
        using Owner=std::conditional_t<Const,const FastDirectHashMap,FastDirectHashMap>;
        Owner* owner_=nullptr; size_t i_=nil;
        Iter(Owner* o,size_t i):owner_(o),i_(i){}
    public:
        using iterator_category=std::forward_iterator_tag;
        using value_type=typename FastDirectHashMap::value_type;
        using difference_type=std::ptrdiff_t;
        using reference=std::conditional_t<Const,const value_type&,value_type&>;
        using pointer=std::conditional_t<Const,const value_type*,value_type*>;
        Iter()=default;
        template<bool C=Const,std::enable_if_t<C,int> =0> Iter(const Iter<false>& x):owner_(x.owner_),i_(x.i_){}
        reference operator*()const{return owner_->value_at(i_);}
        pointer operator->()const{return &**this;}
        Iter& operator++(){i_=owner_->next_index(i_);return *this;}
        Iter operator++(int){auto t=*this;++*this;return t;}
        template<bool C> bool operator==(const Iter<C>& x)const{return owner_==x.owner_ && i_==x.i_;}
        template<bool C> bool operator!=(const Iter<C>& x)const{return !(*this==x);}
    };
    using iterator=Iter<false>;
    using const_iterator=Iter<true>;
    FastDirectHashMap()=default;
    explicit FastDirectHashMap(size_t n,const Hash& h=Hash{}):hash_(h){reserve(n);}
    template<class InputIt> FastDirectHashMap(InputIt f,InputIt l):FastDirectHashMap(){for(;f!=l;++f)insert(*f);}
    FastDirectHashMap(std::initializer_list<value_type> v):FastDirectHashMap(v.size()){for(auto& x:v)insert(x);}
    FastDirectHashMap(const FastDirectHashMap& x):table_(x.table_.capacity()),hash_(x.hash_){
        for(size_t i=x.first_index();i!=nil;i=x.next_index(i)) {
            table_.put(i,x.table_.ctrl[i],x.table_.slots[i].value); ++n_;
        }
    }
    FastDirectHashMap(FastDirectHashMap&& x):FastDirectHashMap(){swap(x);}
    FastDirectHashMap& operator=(FastDirectHashMap x){swap(x);return *this;}
    FastDirectHashMap& operator=(std::initializer_list<value_type> v){FastDirectHashMap tmp(v);swap(tmp);return *this;}
    iterator begin(){return {this,first_index()};} iterator end(){return {this,nil};}
    const_iterator begin()const{return {this,first_index()};} const_iterator end()const{return {this,nil};}
    const_iterator cbegin()const{return begin();} const_iterator cend()const{return end();}
    size_t size()const{return n_;} bool empty()const{return !n_;}
    iterator find(const Key& k){return {this,index_of(k)};}
    const_iterator find(const Key& k)const{return {this,index_of(k)};}
    bool contains(const Key& k)const{return find(k)!=end();}
    size_t count(const Key& k)const{return contains(k);}
    T get(const Key& k)const{auto i=find(k);return i==end()?T{}:i->second;}
    T get(const Key& k,const T& fallback)const{auto i=find(k);return i==end()?fallback:i->second;}
    T& at(const Key& k){auto i=find(k);if(i==end())throw std::out_of_range("HashMap::at");return i->second;}
    const T& at(const Key& k)const{auto i=find(k);if(i==end())throw std::out_of_range("HashMap::at");return i->second;}
    template<class K,class... A> [[gnu::always_inline]] std::pair<iterator,bool> try_emplace_impl(K&& k,A&&... a){
        size_t h=hash_(k);auto q=probe(k,h);
        if(q.index!=nil)return {{this,q.index},false};
        if (n_ + 1 <= limit()) {
            construct(q.bucket,h,std::forward<K>(k),std::forward<A>(a)...);
            return {{this,q.bucket},true};
        }
        // Materialize arguments before rehash: they may refer into this table.
        value_type v(std::piecewise_construct,std::forward_as_tuple(std::forward<K>(k)),std::forward_as_tuple(std::forward<A>(a)...));
        rebuild(cap_for(n_+1));
        size_t p=vacant(h);
        table_.put(p, tag(h,p), std::move_if_noexcept(v)); ++n_;
        return {{this,p},true};
    }
    template<class... A> [[gnu::always_inline]] std::pair<iterator,bool> try_emplace(const Key& k,A&&... a){return try_emplace_impl(k,std::forward<A>(a)...);}
    template<class... A> [[gnu::always_inline]] std::pair<iterator,bool> try_emplace(Key&& k,A&&... a){return try_emplace_impl(std::move(k),std::forward<A>(a)...);}
    [[gnu::always_inline]] T& operator[](const Key& k){return try_emplace(k).first->second;}
    [[gnu::always_inline]] T& operator[](Key&& k){return try_emplace(std::move(k)).first->second;}
    std::pair<iterator,bool> insert(const value_type& v){return try_emplace(v.first,v.second);}
    std::pair<iterator,bool> insert(value_type&& v){return try_emplace(v.first,std::move(v.second));}
    template<class P,std::enable_if_t<std::is_constructible_v<value_type,P&&>,int> =0>
    std::pair<iterator,bool> insert(P&& v){return emplace(std::forward<P>(v));}
    template<class I> void insert(I f,I l){for(;f!=l;++f)insert(*f);}
    void insert(std::initializer_list<value_type> v){insert(v.begin(),v.end());}
    template<class... A> std::pair<iterator,bool> emplace(A&&... a){value_type v(std::forward<A>(a)...);return insert(std::move(v));}
    template<class V> std::pair<iterator,bool> insert_or_assign(const Key& k,V&& v){
        auto r=try_emplace(k,std::forward<V>(v));if(!r.second)r.first->second=std::forward<V>(v);return r;
    }
    template<class V> std::pair<iterator,bool> insert_or_assign(Key&& k,V&& v){
        auto r=try_emplace(std::move(k),std::forward<V>(v));if(!r.second)r.first->second=std::forward<V>(v);return r;
    }
    size_t erase(const Key& k){size_t i=index_of(k);if(i==nil)return 0;erase_at(i);return 1;}
    iterator erase(const_iterator it){
        size_t i=it.i_;
        erase_at(i);
        // A valid iterator, NOT a guarantee of once-only traversal.
        return {this,scan(i)};
    }
    iterator erase(iterator it){return erase(const_iterator(it));}

    // clear keeps the buckets; reset releases them but keeps the hasher.
    void clear(){if(n_){table_.clear();n_=0;}}
    void reset(){table_.reset();n_=0;}
    void reserve(size_t n){if(n>limit())rebuild(cap_for(n));}
    void swap(FastDirectHashMap& x){using std::swap;swap(hash_,x.hash_);table_.swap(x.table_);swap(n_,x.n_);}
    friend void swap(FastDirectHashMap& a,FastDirectHashMap& b){a.swap(b);}
    hasher hash_function()const{return hash_;}
};

template<class Key,class T,class Hash=HashMapDefaultHash<Key>>
using FastHashMap=FastDirectHashMap<Key,T,Hash,false,50>;

template<class Key,class T,class Hash=HashMapDefaultHash<Key>>
using FastHashMapDistance=FastDirectHashMap<Key,T,Hash,true,50>;

template<class Key,class T,class Hash=HashMapDefaultHash<Key>>
using FastHashMapCompact=FastDirectHashMap<Key,T,Hash,true,50,true>;
