#pragma once
#ifndef BONSAI_RENDER_WORLD_HPP
#define BONSAI_RENDER_WORLD_HPP

#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>
#include <entt/entt.hpp>
#include <Gfx/BonsaiGraphics.hpp>
#include "Assets/AssetHandle.hpp"
#include "Assets/Material.hpp"
#include "Assets/Mesh.hpp"
#include "Assets/Texture.hpp"
#include "Renderer/ShaderTypes.hpp"

namespace Bonsai
{
    using MeshId = uint32_t;
    using SamplerId = uint32_t;
    using TextureId = uint32_t;
    using MaterialId = uint32_t;
    using CameraId = uint32_t;
    using RenderObjectId = uint32_t;

    /// @brief Bonsai mesh representation for rendering.
    struct RenderMesh
    {
        uint32_t subMeshOffset;
        uint32_t subMeshCount;
        uint32_t materialOffset;
        uint32_t materialCount;
        GraphicsHandle<GraphicsBuffer> vertexBuffer;
        GraphicsHandle<GraphicsBuffer> indexBuffer;
    };

    /// @brief Bonsai texture representation for rendering.
    struct RenderTexture
    {
        GraphicsHandle<GraphicsTexture> texture;
        GraphicsHandle<GraphicsTextureView> view;
    };

    /// @brief Sort key for geometry draws in the render queue.
    union GeometryDrawSortKey
    {
        struct Fields
        {
            uint64_t cameraId       : 8;
            uint64_t meshId         : 16;
            uint64_t subMeshId      : 16;
            uint64_t objectId       : 24;
        } fields;
        uint64_t value;
    };
    static_assert(sizeof(GeometryDrawSortKey::Fields) == sizeof(uint64_t), "Size of the GeometryDrawSortKey::Fields is not 64 bits!");
    
    /// @brief Geometry draw command in the render queue.
    struct GeometryDrawCommand
    {
        GeometryDrawSortKey sortKey;
        RenderMesh renderMesh;
        SubMesh subMesh;
    };

    /// @brief The RenderWorld contains GPU render data.
    class RenderWorld
    {
    public:
        /// @brief Clear the render world data.
        void Clear();

    public:
        //-- Geometry storage --//
        std::unordered_map<AssetHandle<Mesh>, MeshId> geometryCache;
        std::vector<RenderMesh> renderMeshes;

        //-- Sampler storage --//
        std::unordered_map<AssetHandle<Texture>, SamplerId> samplerCache;        
        std::vector<GraphicsHandle<GraphicsSampler>> samplers;

        //-- Texture storage --//
        std::unordered_map<AssetHandle<Texture>, TextureId> textureCache;
        std::vector<RenderTexture> textures;

        //-- Entity storage --//
        std::unordered_map<entt::entity, CameraId> entityToCamera;
        std::unordered_map<entt::entity, RenderObjectId> entityToRenderObject;

        //-- Host side data buffers --//
        std::vector<Shader::Mesh> meshes;                   //< Mesh shader data
        std::vector<Shader::SubMesh> subMeshes;             //< SubMesh shader data
        std::vector<Shader::Material> materials;            //< Material shader data
        std::vector<Shader::Camera> cameras;                //< Camera shader data
        std::vector<Shader::RenderObject> renderObjects;    //< Render object shader data

        //-- Device side data buffers --//
        SizedGraphicsBuffer meshBuffer;
        SizedGraphicsBuffer subMeshBuffer;
        SizedGraphicsBuffer materialBuffer;
        SizedGraphicsBuffer cameraBuffer;
        SizedGraphicsBuffer renderObjectBuffer;

        //-- Render queues --//
        std::vector<GeometryDrawCommand> geometryRenderQueue;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_WORLD_HPP
