#pragma once
#ifndef BONSAI_GEOMETRY_CACHE_HPP
#define BONSAI_GEOMETRY_CACHE_HPP

#include <atomic>
#include <cstdint>
#include <optional>
#include <Gfx/BonsaiGraphics.hpp>
#include "Assets/AssetHandle.hpp"
#include "Assets/Mesh.hpp"
#include "Renderer/UploadPool.hpp"
#include "Renderer/ShaderTypes.hpp"

namespace Bonsai
{
    using MeshId = uint32_t;
    using SubMeshId = uint32_t;

    /// @brief Invalid mesh id, used to mark invalid meshes.
    static constexpr MeshId     INVALID_MESH_ID     = ~0;

    /// @brief Render representation of Bonsai meshes.
    struct RenderMesh
    {
        uint32_t vertexCount = 0;
        uint32_t indexCount = 0;
        GraphicsHandle<GraphicsBuffer> vertexBuffer;
        GraphicsHandle<GraphicsBuffer> indexBuffer;
    };

    /// @brief Sub-mesh draw range for a render mesh.
    struct SubMeshDrawRange
    {
        uint32_t vertexOffset;
        uint32_t indexOffset;
        uint32_t vertexCount;
        uint32_t indexCount;
    };

    /// @brief The GeometryCache contains a GPU-friendly representation of Bonsai meshes and static geometry data.
    /// Geometry is refcounted, this class is NOT thread safe.
    class GeometryCache
    {
    public:
        /// @brief Add a mesh to the geometry cache.
        /// @param mesh Mesh to add.
        /// @return The assigned mesh id.
        MeshId AddMesh(AssetHandle<Mesh> const& mesh);

        /// @brief Remove a mesh from the geometry cache.
        /// @param mesh Mesh to remove.
        void RemoveMesh(AssetHandle<Mesh> const& mesh);

        /// @brief Check if a mesh exists in the geometry cache.
        /// @param mesh Mesh to check.
        /// @return `true` if the mesh exists in the geometry cache.
        bool HasMesh(AssetHandle<Mesh> const& mesh);

        /// @brief Get the mesh id for a mesh handle.
        /// @param mesh Mesh handle to query.
        /// @return The mesh id.
        MeshId GetMeshId(AssetHandle<Mesh> const& mesh) const;

        /// @brief Get the render mesh associated with a mesh handle.
        /// @param mesh Mesh handle.
        /// @return The optional render mesh.
        std::optional<RenderMesh> GetRenderMesh(AssetHandle<Mesh> const& mesh) const;

        /// @brief Get the sub mesh draw range for a mesh and sub-mesh id.
        /// @param mesh Mesh handle.
        /// @param subMeshId Sub-mesh (local) id in the mesh.
        /// @return Them optional sub-mesh draw range.
        std::optional<SubMeshDrawRange> GetSubMeshDrawRange(AssetHandle<Mesh> const& mesh, SubMeshId subMeshId) const;

        /// @brief Get the size of the mesh buffer in bytes.
        /// @return The mesh buffer size.
        size_t GetMeshBufferSize() const;

        /// @brief Get the size of the sub-mesh buffer in bytes.
        /// @return The sub-mesh buffer size.
        size_t GetSubMeshBufferSize() const;

        /// @brief Get the mesh buffer.
        /// @return The mesh buffer.
        GraphicsHandle<GraphicsBuffer> GetMeshBuffer() const { return _meshBuffer.buffer; }

        /// @brief Get the sub-mesh buffer.
        /// @return The sub-mesh buffer.
        GraphicsHandle<GraphicsBuffer> GetSubMeshBuffer() const { return _subMeshBuffer.buffer; }

        /// @brief Update the mesh buffer sizes, possible reallocating the buffers.
        /// @param graphicsDevice Graphics device to use for buffer creation.
        void UpdateMeshBufferSizes(GraphicsDevice* graphicsDevice);

        /// @brief Upload geometry data using an upload pool.
        /// @param uploadPool Upload pool to use for geometry data upload.
        /// @param commandBuffer Command buffer to use for transfer commands.
        void UploadMeshData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer);

        /// @brief Clear the geometry cache data.
        void Clear();

    private:
        /// @brief Assign a new mesh id, possibly reusing free mesh ids.
        /// @param mesh Mesh to allocate an id for.
        /// @return The assigned mesh id.
        MeshId AssignMeshId(AssetHandle<Mesh> const& mesh);

        /// @brief Get a free sub mesh range that fits the sub-mesh count.
        /// @param subMeshCount Number of sub-meshes that should fit the range.
        /// @return The assigned sub-mesh start offset in the sub-mesh buffer.
        SubMeshId GetFreeSubMeshRange(size_t subMeshCount);

        /// @brief Remove a sub-mesh range, marking it as free.
        /// @param offset Start offset to mark as free.
        /// @param subMeshCount The number of sub-meshes to mark as free.
        void RemoveSubMeshes(SubMeshId offset, size_t subMeshCount);

        /// @brief Compact the sub-mesh free list by merging adjacent free ranges.
        void CompactSubMeshFreeList();

    private:
        /// @brief Cache entry in the geometry cache.
        struct CacheEntry
        {
            uint32_t refCount; // This is not atomic because of move requirements
            MeshId meshId;
        };

        /// @brief Range in the submesh buffer that can be marked as free.
        struct SubMeshFreeRange
        {
            size_t startOffset;
            size_t count;
        };

        //-- Mesh storage --//
        MeshId _maxMeshId = 0;
        std::unordered_map<AssetHandle<Mesh>, CacheEntry> _geometryCache;
        std::vector<MeshId> _meshFreeList;
        std::vector<SubMeshFreeRange> _subMeshFreeList;

        // -- Host side geometry storage --//
        std::vector<RenderMesh> _renderMeshes;
        std::vector<Shader::Mesh> _meshData;
        std::vector<Shader::SubMesh> _subMeshData;

        // -- Device side data buffers --//
        SizedGraphicsBuffer _meshBuffer;
        SizedGraphicsBuffer _subMeshBuffer;
    };
} // namespace Bonsai

#endif //BONSAI_GEOMETRY_CACHE_HPP
