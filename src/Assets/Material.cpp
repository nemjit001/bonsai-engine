#include "Material.hpp"

namespace Bonsai
{
    Material::Material(glm::vec3 const& albedo, float metallic, float roughness)
        :
        _albedo(albedo),
        _metallic(metallic),
        _roughness(roughness)
    {
        //
    }

    void Material::SetAlbedoValue(glm::vec3 const& albedo)
    {
        _isDirty = true;
        _albedo = albedo;
    }

    void Material::SetMetallicValue(float const& metallic)
    {
        _isDirty = true;
        _metallic = metallic;
    }

    void Material::SetRoughnessValue(float const& roughness)
    {
        _isDirty = true;
        _roughness = roughness;
    }

    void Material::SetDiffuseTexture(AssetHandle<Texture> const& texture)
    {
        _isDirty = true;
        _diffuseTexture = texture;
    }
        
    void Material::SetMetallicTexture(AssetHandle<Texture> const& texture)
    {
        _isDirty = true;
        _metallicTexture = texture;
    }

    void Material::SetRoughnessTexture(AssetHandle<Texture> const& texture)
    {
        _isDirty = true;
        _roughnessTexture = texture;
    }
} // namespace Bonsai
