#include "MeshComponent.hpp"

#include <Core/Logger.hpp>
#include "Renderer/RenderManager.hpp"
#include "Services/ServiceLocator.hpp"

namespace Bonsai
{
    void MeshComponent::UpdateMesh(AssetHandle<Mesh> const& meshHandle)
    {
        // TODO(nemjit001): Also explicitly remove mesh from asset manager (decrementing refcount for asset)
        
        // Remove old mesh from geometry cache
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        auto& geometryCache = renderManager->GetGeometryCache();
        geometryCache.RemoveMesh(_meshHandle);

        // Add new mesh to geometry cache
        _meshHandle = meshHandle;
        geometryCache.AddMesh(_meshHandle);
        SPDLOG_TRACE("Updated MeshComponent");
    }

    void MeshComponent::on_construct(entt::registry& registry, entt::entity const& entity)
    {
        // Get constructed mesh component
        MeshComponent const& meshComponent = registry.get<MeshComponent>(entity);

        // Register mesh handle with geometry cache
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        auto& geometryCache = renderManager->GetGeometryCache();
        geometryCache.AddMesh(meshComponent.GetMeshHandle());

        // Register render object in render world
        auto& renderWorld = renderManager->GetRenderWorld();
        renderWorld.AddRenderObject(entity);

        SPDLOG_TRACE("Constructed MeshComponent");
    }

    void MeshComponent::on_destroy(entt::registry& registry, entt::entity const& entity)
    {
        // Get destroyed mesh component
        MeshComponent const& meshComponent = registry.get<MeshComponent>(entity);

        // Remove mesh handle from geometry cache
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        auto& geometryCache = renderManager->GetGeometryCache();
        geometryCache.RemoveMesh(meshComponent.GetMeshHandle());

        // Remove render object from render world
        auto& renderWorld = renderManager->GetRenderWorld();
        renderWorld.RemoveRenderObject(entity);

        SPDLOG_TRACE("Destroyed MeshComponent");
    }
} // namespace Bonsai

