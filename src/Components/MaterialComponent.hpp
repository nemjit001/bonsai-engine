#pragma once
#ifndef BONSAI_MATERIAL_COMPONENT_HPP
#define BONSAI_MATERIAL_COMPONENT_HPP

#include <entt/entt.hpp>
#include "Assets/AssetManager.hpp"
#include "Assets/Material.hpp"
#include "Rendering/RenderTypes.hpp"

namespace Bonsai
{
    class MaterialComponent
    {
    public:
        MaterialComponent() = default;
        MaterialComponent(AssetHandle<Material> const& materialHandle);

        static void on_construct(entt::registry& registry, entt::entity const& entity);
        static void on_destroy(entt::registry& registry, entt::entity const& entity);

        MaterialId GetMaterialId() const { return _materialId; }

    private:
        AssetHandle<Material> _materialHandle = AssetHandle<Material>();
        MaterialId _materialId = INVALID_RENDER_ID;
        TextureId _textureIds[MaterialTextureSlotCount];
    };
} // namespace Bonsai

#endif //BONSAI_MATERIAL_COMPONENT_HPP
