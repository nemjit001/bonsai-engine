#pragma once
#ifndef BONSAI_ASSET_HPP
#define BONSAI_ASSET_HPP

#include <cstddef>
#include <typeindex>

namespace Bonsai
{
    using TypeId = std::type_index;

    /// @brief The TypeErasedAsset interface exposes type erased asset behaviour.
    class TypeErasedAsset
    {
    public:
        TypeErasedAsset() = default;
        virtual ~TypeErasedAsset() = default;

        TypeErasedAsset(TypeErasedAsset const&) = default;
        TypeErasedAsset& operator=(TypeErasedAsset const&) = default;

        /// @brief Get the asset type id.
        /// @return The asset type id.
        virtual TypeId GetTypeId() const = 0;
    };

    /// @brief The Asset mixin marks a type as a Bonsai asset.
    template<typename Type>
    class Asset : public TypeErasedAsset
    {
    public:
        TypeId GetTypeId() const override final { return std::type_index(typeid(Type)); }
    };
} // namespace Bonsai

#endif //BONSAI_ASSET_HPP
