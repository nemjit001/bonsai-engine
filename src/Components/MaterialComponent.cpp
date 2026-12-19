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
        auto const material = that._materialHandle.GetAsset();

        that._materialId = renderManager->AddMaterial(that._materialHandle);
        for (size_t i = 0; i < MaterialTextureSlotCount; i++) {
            that._textureIds[i] = renderManager->AddTexture(material->GetTexture(static_cast<MaterialTextureSlot>(i)));
        }

        SPDLOG_TRACE("Constructed MaterialComponent for entity {}", entt::to_integral(entity));
    }

    void MaterialComponent::on_destroy(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        MaterialComponent& that = registry.get<MaterialComponent>(entity);
        auto const material = that._materialHandle.GetAsset();

        renderManager->RemoveMaterial(that._materialId);
        for (size_t i = 0; i < MaterialTextureSlotCount; i++) {
            renderManager->RemoveTexture(that._textureIds[i]);
        }

        SPDLOG_TRACE("Destroyed MaterialComponent for entity {}", entt::to_integral(entity));
    }
} // namespace Bonsai
