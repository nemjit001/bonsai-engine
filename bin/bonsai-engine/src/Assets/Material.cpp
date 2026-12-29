#include "Material.hpp"

namespace Bonsai
{
    Material::Material(
        glm::vec4 albedo,
        float metallic,
        float roughness,
        float alphaCutoff,
        bool useTransparency,
        std::optional<AssetHandle<Texture>> albedoMap,
        std::optional<AssetHandle<Texture>> normalMap,
        std::optional<AssetHandle<Texture>> metallicRoughnessMap
    )
        :
        albedo(albedo),
        metallic(metallic),
        roughness(roughness),
        alphaCutoff(alphaCutoff),
        useTransparency(useTransparency),
        albedoMap(albedoMap),
        normalMap(normalMap),
        metallicRoughnessMap(metallicRoughnessMap)
    {
        //
    }
} // namespace Bonsai
