#pragma once
#ifndef BONSAI_MESH_COMPONENT_HPP
#define BONSAI_MESH_COMPONENT_HPP

#include <entt/entt.hpp>
#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"
#include "Rendering/RenderTypes.hpp"

namespace Bonsai
{
    /// @brief The Mesh Component stores mesh data for an entity.
    class MeshComponent
    {
    public:
        MeshComponent() = default;
        MeshComponent(AssetHandle<Mesh> const& meshHandle);

        static void on_construct(entt::registry& registry, entt::entity const& entity);
        static void on_destroy(entt::registry& registry, entt::entity const& entity);

        RenderObjectId GetRenderObjectId() const { return _renderObjectId; }

        MeshId GetMeshId() const { return _meshId; }

    private:
        AssetHandle<Mesh> _meshHandle = AssetHandle<Mesh>();
        RenderObjectId _renderObjectId = INVALID_RENDER_ID;
        MeshId _meshId = INVALID_RENDER_ID;
    };
} // namespace Bonsai

#endif //BONSAI_MESH_COMPONENT_HPP
