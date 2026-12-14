#pragma once
#ifndef BONSAI_MESH_COMPONENT_HPP
#define BONSAI_MESH_COMPONENT_HPP

#include <entt/entt.hpp>
#include "Rendering/RenderTypes.hpp"
#include "Assets/AssetHandle.hpp"
#include "Assets/Mesh.hpp"

namespace Bonsai
{
    /// @brief The Mesh Component stores mesh data for an entity.
    class MeshComponent
    {
    public:
        explicit constexpr MeshComponent(AssetHandle<Mesh> const& meshHandle)
            : _meshHandle(meshHandle) {}

        /// @brief Get the render object id for the mesh component.
        /// @return The render object id.
        RenderObjectId GetRenderObjectId() const;

        /// @brief Get the mesh id for the mesh component.
        /// @return The mesh id.
        MeshId GetMeshId() const;

        /// @brief Get the material id the mesh.
        /// @return The material id.
        MaterialId GetMaterialId() const;

        /// @brief Get the mesh handle stored in the mesh component.
        /// @return The mesh handle.
        AssetHandle<Mesh> const& GetMeshHandle() const;

        static void on_construct(entt::registry& registry, entt::entity const& entity);
        static void on_destroy(entt::registry& registry, entt::entity const& entity);

    private:
        AssetHandle<Mesh> _meshHandle;
        RenderObjectId _renderObjectId = INVALID_RENDER_OBJECT_ID;
        MeshId _meshId = INVALID_MESH_ID;
        MaterialId _materialId = INVALID_MATERIAL_ID;
    };
} // namespace Bonsai

#endif //BONSAI_MESH_COMPONENT_HPP
