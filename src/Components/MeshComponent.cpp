#include "MeshComponent.hpp"

#include <Core/Logger.hpp>
#include "Rendering/RenderManager.hpp"
#include "Services/ServiceLocator.hpp"

namespace Bonsai
{
    MeshComponent::MeshComponent(AssetHandle<Mesh> const& meshHandle)
        :
        _meshHandle(meshHandle)
    {
        //
    }
    
    void MeshComponent::on_construct(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        MeshComponent& that = registry.get<MeshComponent>(entity);
        that._renderObjectId = renderManager->AddRenderObject(entity);
        that._meshId = renderManager->AddMesh(that._meshHandle);

        SPDLOG_TRACE("Constructed MeshComponent for entity {}", entt::to_integral(entity));
    }

    void MeshComponent::on_destroy(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        MeshComponent& that = registry.get<MeshComponent>(entity);
        renderManager->RemoveRenderObject(that._renderObjectId);
        renderManager->RemoveMesh(that._meshId);
        
        SPDLOG_TRACE("Destroyed MeshComponent for entity {}", entt::to_integral(entity));
    }
} // namespace Bonsai
