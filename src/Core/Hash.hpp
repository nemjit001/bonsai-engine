#pragma once
#ifndef BONSAI_HASH_HPP
#define BONSAI_HASH_HPP

#include <type_traits>

namespace Bonsai
{
    /// @brief Combine a hashed value with a seed value. Inspired by Boost hash_combine https://www.boost.org/doc/libs/1_67_0/doc/html/hash/combine.html
    /// @tparam T Type to hash.
    /// @param seed Seed value, can be initialized to 0 for first combination.
    /// @param v Value to hash.
    template <class T>
    constexpr void HashCombine(std::size_t& seed, T const& v)
    {
        std::hash<T> hasher;
        seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }
} // namespace Bonsai

#endif //BONSAI_HASH_HPP
