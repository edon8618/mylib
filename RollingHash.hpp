// https://github.com/edon8618/mylib/blob/main/docs/RollingHash.md
#pragma once

#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <random>
#include <string>
#include <type_traits>
#include <vector>

struct RollingHash {
    static constexpr std::uint64_t MOD = (1ULL << 61) - 1;
    inline static std::uint64_t base = 0;
    inline static std::vector<std::uint64_t> power = {1};

    std::vector<std::uint64_t> hash;

    static void init_base() {
        if (base != 0) return;
        std::random_device rd;
        const auto now = static_cast<std::uint64_t>(
            std::chrono::steady_clock::now().time_since_epoch().count());
        std::seed_seq seq{rd(), rd(), rd(), rd(),
                          static_cast<std::uint32_t>(now),
                          static_cast<std::uint32_t>(now >> 32)};
        std::mt19937_64 rng(seq);
        seed = rng();
        base = std::uniform_int_distribution<std::uint64_t>(2, MOD - 2)(rng);
    }

    RollingHash(const std::string& s) {
        build(s, [](char x) { return static_cast<unsigned char>(x); });
    }

    template<class T, std::enable_if_t<std::is_integral_v<T> && (sizeof(T) <= sizeof(std::uint64_t)), int> = 0>
    RollingHash(const std::vector<T>& s) {
        build(s, [](T x) -> std::uint64_t {
            if constexpr (std::is_same_v<T, char>) {
                return static_cast<unsigned char>(x);
            } else {
                return static_cast<std::uint64_t>(x);
            }
        });
    }

    template<class T, class F>
    RollingHash(const std::vector<T>& s, F&& encode) {
        build(s, encode);
    }

    // [l, r)
    std::uint64_t get(int l, int r) const {
        assert(0 <= l && l <= r && static_cast<std::size_t>(r) < hash.size());
        std::uint64_t ret = hash[r] + MOD - Mul(hash[l], power[r - l]);
        if (ret >= MOD) ret -= MOD;
        return ret;
    }

    // len2 must be within the precomputed power table.
    static std::uint64_t concat(std::uint64_t h1, std::uint64_t h2, int len2) {
        assert(h1 < MOD && h2 < MOD);
        assert(0 <= len2 && static_cast<std::size_t>(len2) < power.size());
        std::uint64_t ret = Mul(h1, power[len2]) + h2;
        if (ret >= MOD) ret -= MOD;
        return ret;
    }

    // Concatenate two half-open intervals of this sequence.
    std::uint64_t concat(int l1, int r1, int l2, int r2) const {
        return concat(get(l1, r1), get(l2, r2), r2 - l2);
    }

private:
    inline static std::uint64_t seed = 0;

    static inline std::uint64_t splitmix64(std::uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    static inline std::uint64_t reduce(std::uint64_t x) {
        x = (x & MOD) + (x >> 61);
        if (x >= MOD) x -= MOD;
        return x;
    }

    static inline std::uint64_t Mul(std::uint64_t a, std::uint64_t b) {
        __uint128_t t = static_cast<__uint128_t>(a) * b;
        t = (t >> 61) + (t & MOD);
        if (t >= MOD) t -= MOD;
        return static_cast<std::uint64_t>(t);
    }

    template<class S, class F>
    void build(const S& s, F&& encode) {
        init_base();
        const std::size_t n = s.size();
        assert(n <= static_cast<std::size_t>(std::numeric_limits<int>::max()));
        hash.assign(n + 1, 0);
        while (power.size() <= n) {
            power.push_back(Mul(power.back(), base));
        }
        for (std::size_t i = 0; i < n; ++i) {
            const auto x = static_cast<std::uint64_t>(std::invoke(encode, s[i]));
            const auto v = reduce(splitmix64(x + seed));
            std::uint64_t ret = Mul(hash[i], base) + v;
            if (ret >= MOD) ret -= MOD;
            hash[i + 1] = ret;
        }
    }
};
