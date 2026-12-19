#include "MaterialComponent.hpp"

#include <Core/Logger.hpp>
#include "Rendering/RenderManager.hpp"
#include "Services/ServiceLocator.hpp"

namespace Bonsai
{
    MaterialComponent::MaterialComponent(AssetHandle<Material> const& materialHandle)
        :
        _materialHandle(materialHandle)
    {
        //
    }
    
    void MaterialComponent::on_construct(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        MaterialComponent& that = registry.get<MaterialComponent>(entity);
        that._materialId = renderManager->AddMaterial(that._materialHandle);

        SPDLOG_TRACE("Constructed MaterialComponent for entity {}", entt::to_integral(entity));
    }

    void MaterialComponent::on_destroy(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        MaterialComponent& that = registry.get<MaterialComponent>(entity);
        renderManager->RemoveMaterial(that._materialId);

        SPDLOG_TRACE("Destroyed MaterialComponent for entity {}", entt::to_integral(entity));
    }
} // namespace Bonsai
