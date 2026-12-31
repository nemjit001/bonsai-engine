#include "MaterialComponent.hpp"

#include <Core/Logger.hpp>

namespace Bonsai
{
    void MaterialComponent::on_construct(entt::registry& registry, entt::entity const& entity)
    {
        MaterialComponent& that = registry.get<MaterialComponent>(entity);
        that.RegisterRenderData();
        BONSAI_LOG_TRACE("Constructed MaterialComponent for entity {}", entt::to_integral(entity));
    }

    void MaterialComponent::on_destroy(entt::registry& registry, entt::entity const& entity)
    {
        MaterialComponent& that = registry.get<MaterialComponent>(entity);
        that.RemoveRenderData();
        BONSAI_LOG_TRACE("Destroyed MaterialComponent for entity {}", entt::to_integral(entity));
    }

    void MaterialComponent::SetMaterial(AssetHandle<Material> const& material)
    {
        // Don't do anything if this is the same asset handle
        if (material == _material) {
            return;
        }

        // Remove old render data
        RemoveRenderData();

        // Set new material handle and register render data
        _material = material;
        RegisterRenderData();
    }

    void MaterialComponent::RegisterRenderData()
    {
        // TODO(nemjit001):
        // [ ] Create material
        // [ ] Create all non-empty textures

        BONSAI_LOG_TRACE("Registered render data for MeshComponent");
    }

    void MaterialComponent::RemoveRenderData()
    {
        // TODO(nemjit001):
        // [ ] Remove cached material id
        // [ ] Remove cached texture ids

        BONSAI_LOG_TRACE("Removed render data for MeshComponent");
    }
} // namespace Bonsai
