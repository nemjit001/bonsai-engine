#include "MeshComponent.hpp"

#include <Core/Logger.hpp>
#include "Renderer/RenderManager.hpp"
#include "Services/ServiceLocator.hpp"

namespace Bonsai
{
    void MeshComponent::UpdateMesh(AssetHandle<Mesh> const& meshHandle)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        auto& geometryCache = renderManager->GetGeometryCache();
        geometryCache.RemoveMesh(_meshHandle);

        _meshHandle = meshHandle;
        _meshId = geometryCache.AddMesh(_meshHandle);

        SPDLOG_TRACE("Updated MeshComponent");
    }

    void MeshComponent::on_construct(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        MeshComponent& meshComponent = registry.get<MeshComponent>(entity);

        // Register render object in render world
        auto& renderWorld = renderManager->GetRenderWorld();
        meshComponent._renderObjectId = renderWorld.AddRenderObject(entity);

        // Register mesh handle with geometry cache
        auto& geometryCache = renderManager->GetGeometryCache();
        meshComponent._meshId = geometryCache.AddMesh(meshComponent._meshHandle);

        SPDLOG_TRACE("Constructed MeshComponent");
    }

    void MeshComponent::on_destroy(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        MeshComponent const& meshComponent = registry.get<MeshComponent>(entity);

        // Remove render object from render world
        auto& renderWorld = renderManager->GetRenderWorld();
        renderWorld.RemoveRenderObject(entity);

        // Remove mesh handle from geometry cache
        auto& geometryCache = renderManager->GetGeometryCache();
        geometryCache.RemoveMesh(meshComponent._meshHandle);

        SPDLOG_TRACE("Destroyed MeshComponent");
    }
} // namespace Bonsai

