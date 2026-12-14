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

    bool Material::HasTexture(MaterialTextureSlot slot) const
    {
        return GetTexture(slot).IsValid();
    }

    AssetHandle<Texture> Material::GetTexture(MaterialTextureSlot slot) const
    {
        return _textures[static_cast<size_t>(slot)];
    }

    void Material::SetTexture(MaterialTextureSlot slot, AssetHandle<Texture> const& texture)
    {
        _isDirty = true;
        _textures[static_cast<size_t>(slot)] = texture;
    }
} // namespace Bonsai
