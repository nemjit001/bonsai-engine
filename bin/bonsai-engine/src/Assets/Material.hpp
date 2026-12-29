#pragma once
#ifndef BONSAI_MATERIAL_HPP
#define BONSAI_MATERIAL_HPP

#include <optional>
#include <Math/Math.hpp>
#include "Assets/Asset.hpp"
#include "Assets/AssetManager.hpp"
#include "Assets/Texture.hpp"

namespace Bonsai
{
    /// @brief The Material class represents a host-side Bonsai material asset.
    class Material final : public Asset<Material>
    {
    public:
        Material() = default;
        Material(
            glm::vec4 albedo,
            float metallic,
            float roughness,
            float alphaCutoff,
            bool useTransparency,
            std::optional<AssetHandle<Texture>> albedoMap = {},
            std::optional<AssetHandle<Texture>> normalMap = {},
            std::optional<AssetHandle<Texture>> metallicRoughnessMap = {}
        );

        glm::vec4 albedo = { 0.5F, 0.5F, 0.5F, 1.0F };
        float metallic = 0.0F;
        float roughness = 0.5F;
        float alphaCutoff = 0.5F;
        bool useTransparency = false;
        std::optional<AssetHandle<Texture>> albedoMap = {};
        std::optional<AssetHandle<Texture>> normalMap = {};
        std::optional<AssetHandle<Texture>> metallicRoughnessMap = {};
    };
} // namespace Bonsai

#endif //BONSAI_MATERIAL_HPP
