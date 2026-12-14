#pragma once
#ifndef BONSAI_MATERIAL_HPP
#define BONSAI_MATERIAL_HPP

#include <Math/Math.hpp>
#include "Assets/AssetHandle.hpp"
#include "Assets/AssetType.hpp"
#include "Assets/Texture.hpp"

namespace Bonsai
{
    /// @brief Enumeration of material texture slots
    enum class MaterialTextureSlot : uint32_t
    {
        AlbedoMap       = 0,
        NormalMap       = 1,
        MetallicMap     = 2,
        RoughnessMap    = 3,
        Count,
    };
    static constexpr size_t MaterialTextureSlotCount = static_cast<size_t>(MaterialTextureSlot::Count);

    /// @brief The Material asset type contains host-side material data for rendering.
    class Material : public IAssetType
    {
    public:
        Material() = default;
        Material(glm::vec3 const& albedo, float metallic, float roughness);

        /// @brief Get the dirty flag for the material. This will be set when host-side data is updated.
        /// @return The dirty flag for the material.
        bool GetDirtyFlag() const { return _isDirty; }

        /// @brief Set the dirty flag for the material.
        /// @param isDirty The new dirty flag value for the material.
        void SetDirtyFlag(bool isDirty) { _isDirty = isDirty; }

        /// @brief Get the material albedo value.
        /// @return The material albedo value.
        glm::vec3 const& GetAlbedoValue() const { return _albedo; }

        /// @brief Get the material metallic value.
        /// @return The material metallic value.
        float GetMetallicValue() const { return _metallic; }

        /// @brief Get the material roughness value.
        /// @return The material roughness value.
        float GetRoughnessValue() const { return _roughness; }

        /// @brief Set the material albedo value.
        /// @param albedo The new value.
        void SetAlbedoValue(glm::vec3 const& albedo);

        /// @brief Set the material metallic value.
        /// @param albedo The new value.
        void SetMetallicValue(float const& metallic);

        /// @brief Set the material roughness value.
        /// @param albedo The new value.
        void SetRoughnessValue(float const& roughness);

        /// @brief Check if the material has a texture in a texture slot.
        /// @param slot Texture slot to check.
        /// @return Whether the material has a bound texture.
        bool HasTexture(MaterialTextureSlot slot) const;

        /// @brief Get the texture in a texture slot.
        /// @param slot Texture slot to retrieve.
        /// @return The texture asset handle in the texture slot.
        AssetHandle<Texture> GetTexture(MaterialTextureSlot slot) const;

        /// @brief Set the texture in a texture slot.
        /// @param slot Texture slot to set.
        /// @param texture Texture to set.
        void SetTexture(MaterialTextureSlot slot, AssetHandle<Texture> const& texture);

    private:
        bool _isDirty = true;
        glm::vec3 _albedo = { 0.5F, 0.5F, 0.5F };
        float _metallic = 0.0F;
        float _roughness = 0.5F;
        AssetHandle<Texture> _textures[MaterialTextureSlotCount] = {};
    };
} // namespace Bonsai

#endif //BONSAI_MATERIAL_HPP
