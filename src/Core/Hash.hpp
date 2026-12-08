#pragma once
#ifndef BONSAI_HASH_HPP
#define BONSAI_HASH_HPP

#include <type_traits>

namespace Bonsai
{
    template <class T>
    constexpr void HashCombine(std::size_t& seed, T const& v)
    {
        std::hash<T> hasher;
        seed ^= hasher(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }
} // namespace Bonsai

#endif //BONSAI_HASH_HPP
