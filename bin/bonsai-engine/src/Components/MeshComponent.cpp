#include "MeshComponent.hpp"

#include <Core/Logger.hpp>

namespace Bonsai
{
    void MeshComponent::on_construct(entt::registry& registry, entt::entity const& entity)
    {
        MeshComponent& that = registry.get<MeshComponent>(entity);
        that.RegisterRenderData();
        BONSAI_LOG_TRACE("Constructed MeshComponent for entity {}", entt::to_integral(entity));
    }

    void MeshComponent::on_destroy(entt::registry& registry, entt::entity const& entity)
    {
        MeshComponent& that = registry.get<MeshComponent>(entity);
        that.RemoveRenderData();
        BONSAI_LOG_TRACE("Destroyed MeshComponent for entity {}", entt::to_integral(entity));
    }

    void MeshComponent::SetMesh(AssetHandle<Mesh> const& mesh)
    {
        // Don't do anything if this is the same asset handle
        if (mesh == _mesh) {
            return;
        }

        // Remove old render data
        RemoveRenderData();

        // Set new mesh handle and register render data
        _mesh = mesh;
        RegisterRenderData();
    }
    
    void MeshComponent::RegisterRenderData()
    {
        // TODO(nemjit001):
        // [ ] Create mesh

        BONSAI_LOG_TRACE("Registered render data for MeshComponent");
    }
    
    void MeshComponent::RemoveRenderData()
    {
        // TODO(nemjit001):
        // [ ] Remove cached mesh id

        BONSAI_LOG_TRACE("Removed render data for MeshComponent");
    }
} // namespace Bonsai
