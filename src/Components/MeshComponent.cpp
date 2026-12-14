#include "MeshComponent.hpp"

#include <Core/Logger.hpp>
#include "Scene/SceneManager.hpp"
#include "Services/ServiceLocator.hpp"

namespace Bonsai
{
    RenderObjectId MeshComponent::GetRenderObjectId() const
    {
        return _renderObjectId;
    }

    MeshId MeshComponent::GetMeshId() const
    {
        return _meshId;
    }
    
    MaterialId MeshComponent::GetMaterialId() const
    {
        return _materialId;
    }
    
    AssetHandle<Mesh> const& MeshComponent::GetMeshHandle() const
    {
        return _meshHandle;
    }

    void MeshComponent::on_construct(entt::registry& registry, entt::entity const& entity)
    {
        MeshComponent& meshComponent = registry.get<MeshComponent>(entity);

        // Register render object entity handle with render world
        SceneManager* sceneManager = ServiceLocator::GetSceneManager();
        auto& renderWorld = sceneManager->GetActiveScene().GetRenderWorld();
        meshComponent._renderObjectId = renderWorld.AddRenderObject(entity);
        
        SPDLOG_TRACE("Constructed MeshComponent");
    }

    void MeshComponent::on_destroy(entt::registry& registry, entt::entity const& entity)
    {
        // Remove render object entity from render world
        SceneManager* sceneManager = ServiceLocator::GetSceneManager();
        auto& renderWorld = sceneManager->GetActiveScene().GetRenderWorld();
        renderWorld.RemoveRenderObject(entity);

        SPDLOG_TRACE("Destroyed MeshComponent");
    }
} // namespace Bonsai

