#pragma once
#ifndef BONSAI_MESH_COMPONENT_HPP
#define BONSAI_MESH_COMPONENT_HPP

#include <entt/entt.hpp>
#include "Renderer/Storage/GeometryCache.hpp"
#include "Renderer/Storage/MaterialCache.hpp"
#include "Renderer/Storage/RenderWorld.hpp"
#include "Renderer/Storage/TextureCache.hpp"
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

        /// @brief Get the material id for a sub-mesh.
        /// @param subMeshId Sub-mesh id.
        /// @return The material id.
        MaterialId GetMaterialId(SubMeshId const& subMeshId) const;

        /// @brief Get the mesh handle stored in the mesh component.
        /// @return The mesh handle.
        AssetHandle<Mesh> const& GetMeshHandle() const;

        static void on_construct(entt::registry& registry, entt::entity const& entity);
        static void on_destroy(entt::registry& registry, entt::entity const& entity);

    private:
        /// @brief Register a material texture with the texture cache, associating the texture id and sampler id with
        /// the material in the material cache.
        /// @param materialCache Material cache that contains the material.
        /// @param textureCache Texture cache to store the texture and sampler in.
        /// @param materialId Material id in the material cache.
        /// @param material Material containing the texture.
        /// @param slot Texture slot to register.
        static void RegisterTexture(
            MaterialCache& materialCache,
            TextureCache& textureCache,
            MaterialId const& materialId,
            Material const* material,
            MaterialTextureSlot slot
        );

        /// @brief Remove a material texture from the texture cache, also clearing the texture binding in the
        /// material cache.
        /// @param materialCache Material cache that contains the material.
        /// @param textureCache Texture cache to remove the texture and sampler from.
        /// @param materialId Material id in the material cache.
        /// @param material Material containing the texture.
        /// @param slot Texture slot to remove.
        static void RemoveTexture(
            MaterialCache& materialCache,
            TextureCache& textureCache,
            MaterialId const& materialId,
            Material const* material,
            MaterialTextureSlot slot
        );

    private:
        RenderObjectId _renderObjectId = INVALID_RENDER_OBJECT_ID;
        MeshId _meshId = INVALID_MESH_ID;
        std::vector<MaterialId> _materialIds = {};

        AssetHandle<Mesh> _meshHandle = AssetHandle<Mesh>();
        std::vector<AssetHandle<Material>> _materialHandles;
    };
} // namespace Bonsai

#endif //BONSAI_MESH_COMPONENT_HPP
