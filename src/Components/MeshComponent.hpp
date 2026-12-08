#pragma once
#ifndef BONSAI_MESH_COMPONENT_HPP
#define BONSAI_MESH_COMPONENT_HPP

#include <entt/entt.hpp>
#include "Renderer/GeometryCache.hpp"
#include "Renderer/RenderWorld.hpp"
#include "Assets/AssetHandle.hpp"
#include "Assets/Mesh.hpp"

namespace Bonsai
{
    /// @brief The Mesh Component stores a host-side mesh for an entity.
    class MeshComponent
    {
    public:
        constexpr MeshComponent(AssetHandle<Mesh> const& meshHandle)
            : _meshHandle(meshHandle) {}

        void UpdateMesh(AssetHandle<Mesh> const& meshHandle);

        RenderObjectId GetRenderObjectId() const { return _renderObjectId; }

        MeshId GetMeshId() const { return _meshId; }
        
        AssetHandle<Mesh> const& GetMeshHandle() const { return _meshHandle; }

        static void on_construct(entt::registry& registry, entt::entity const& entity);
        static void on_destroy(entt::registry& registry, entt::entity const& entity);

    private:
        RenderObjectId _renderObjectId = INVALID_RENDER_OBJECT_ID;
        MeshId _meshId = INVALID_MESH_ID;
        AssetHandle<Mesh> _meshHandle = AssetHandle<Mesh>();
    };
} // namespace Bonsai

#endif //BONSAI_MESH_COMPONENT_HPP
