#pragma once
#ifndef BONSAI_MATERIAL_HPP
#define BONSAI_MATERIAL_HPP

#include <Math/Math.hpp>
#include "Assets/AssetHandle.hpp"
#include "Assets/AssetType.hpp"
#include "Assets/Texture.hpp"

namespace Bonsai
{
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

        /// @brief Check if the material has a diffuse texture.
        /// @return `true` if the material has a valid diffuse texture.
        bool HasDiffuseTexture() const { return _diffuseTexture.IsValid(); }

        /// @brief Check if the material has a normal texture.
        /// @return `true` if the material has a valid normal texture.
        bool HasNormalTexture() const { return _normalTexture.IsValid(); }

        /// @brief Check if the material has a metallic texture.
        /// @return `true` if the material has a valid metallic texture.
        bool HasMetallicTexture() const { return _metallicTexture.IsValid(); }

        /// @brief Check if the material has a roughness texture.
        /// @return `true` if the material has a valid roughness texture.
        bool HasRoughnessTexture() const { return _roughnessTexture.IsValid(); }

        /// @brief Get the diffuse texture.
        /// @return The stored diffuse texture.
        AssetHandle<Texture> GetDiffuseTexture() const { return _diffuseTexture; }
        
        /// @brief Get the normal texture.
        /// @return The stored normal texture.
        AssetHandle<Texture> GetNormalTexture() const { return _normalTexture; }

        /// @brief Get the metallic texture.
        /// @return The stored metallic texture.
        AssetHandle<Texture> GetMetallicTexture() const { return _metallicTexture; }

        /// @brief Get the roughness texture.
        /// @return The stored roughness texture.
        AssetHandle<Texture> GetRoughnessTexture() const { return _roughnessTexture; }

        /// @brief Set the diffuse texture.
        /// @param texture Diffuse texture.
        void SetDiffuseTexture(AssetHandle<Texture> const& texture);
        
        /// @brief Set the diffuse texture.
        /// @param texture Diffuse texture.
        void SetNormalTexture(AssetHandle<Texture> const& texture);
        
        /// @brief Set the metallic texture.
        /// @param texture Metallic texture.
        void SetMetallicTexture(AssetHandle<Texture> const& texture);

        /// @brief Set the roughness texture.
        /// @param texture Roughness texture.
        void SetRoughnessTexture(AssetHandle<Texture> const& texture);

    private:
        bool _isDirty = true;
        glm::vec3 _albedo = { 0.5F, 0.5F, 0.5F };
        float _metallic = 0.0F;
        float _roughness = 0.5F;
        AssetHandle<Texture> _diffuseTexture = {};
        AssetHandle<Texture> _normalTexture = {};
        AssetHandle<Texture> _metallicTexture = {};
        AssetHandle<Texture> _roughnessTexture = {};
    };
} // namespace Bonsai

#endif //BONSAI_MATERIAL_HPP
