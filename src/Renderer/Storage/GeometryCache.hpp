#pragma once
#ifndef BONSAI_GEOMETRY_CACHE_HPP
#define BONSAI_GEOMETRY_CACHE_HPP

#include <cstdint>
#include <optional>
#include <unordered_map>
#include <vector>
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
    static constexpr MeshId INVALID_MESH_ID = ~0;

    /// @brief Render representation of Bonsai meshes.
    struct RenderMesh
    {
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
    private:
        explicit GeometryCache(GraphicsDevice* graphicsDevice);

    public:
        /// @brief Create a geometry cache.
        /// @param graphicsDevice Graphics device to use in the geometry cache.
        /// @return The geometry cache.
        static std::optional<GeometryCache> Create(GraphicsDevice* graphicsDevice);

        /// @brief Add a mesh to the geometry cache.
        /// @param mesh Mesh to add.
        /// @return The assigned mesh id.
        MeshId AddMesh(AssetHandle<Mesh> const& mesh);

        /// @brief Remove a mesh from the geometry cache.
        /// @param mesh Mesh to remove.
        void RemoveMesh(AssetHandle<Mesh> const& mesh);

        /// @brief Set the material id for a sub-mesh. The material id is a global id returned by the material cache.
        /// @param meshId Mesh id to update sub-mesh for.
        /// @param subMeshId Sub-mesh id to update (local to the mesh).
        /// @param materialId Material id to set.
        void SetSubMeshMaterialId(MeshId const& meshId, SubMeshId const& subMeshId, uint32_t materialId);

        /// @brief Get the render mesh associated with a mesh handle.
        /// @param mesh Mesh handle.
        /// @return The optional render mesh.
        std::optional<RenderMesh> GetRenderMesh(MeshId const& meshId) const;

        /// @brief Get the sub mesh draw range for a mesh and sub-mesh id.
        /// @param mesh Mesh handle.
        /// @param subMeshId Sub-mesh id in the mesh (local to the mesh).
        /// @return Them optional sub-mesh draw range.
        std::optional<SubMeshDrawRange> GetSubMeshDrawRange(MeshId const& meshId, SubMeshId const& subMeshId) const;

        /// @brief Get the size of the host-side mesh buffer in bytes.
        /// @return The mesh buffer size.
        size_t GetMeshBufferSize() const;

        /// @brief Get the size of the host-side sub-mesh buffer in bytes.
        /// @return The sub-mesh buffer size.
        size_t GetSubMeshBufferSize() const;

        /// @brief Get the mesh buffer.
        /// @return The mesh buffer.
        GraphicsHandle<GraphicsBuffer> GetMeshBuffer() const { return _meshBuffer.buffer; }

        /// @brief Get the sub-mesh buffer.
        /// @return The sub-mesh buffer.
        GraphicsHandle<GraphicsBuffer> GetSubMeshBuffer() const { return _subMeshBuffer.buffer; }

        /// @brief Upload geometry data using an upload pool.
        /// @param uploadPool Upload pool to use for geometry data upload.
        /// @param commandBuffer Command buffer to use for transfer commands.
        void UploadMeshData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer);

        /// @brief Clear the geometry cache.
        void Clear();

    private:
        /// @brief Allocate the next free mesh id.
        /// @return The next free mesh id.
        MeshId AllocateMeshId();

        /// @brief Allocate a sub-mesh range.
        /// @param subMeshCount Sub-mesh count needed in the range.
        /// @return The start offset of the sub-mesh range.
        size_t AllocateSubMeshRange(size_t subMeshCount);

        /// @brief Free a mesh in the geometry cache.
        /// @param meshId Mesh id to free.
        void FreeMeshId(MeshId const& meshId);

        /// @brief Mark a sub-mesh range as free.
        /// @param subMeshOffset Start offset of the sub-mesh range.
        /// @param subMeshCount Number of sub-meshes in the range.
        void FreeSubMeshRange(size_t subMeshOffset, size_t subMeshCount);

        /// @brief Reallocate geometry cache buffers if required. This will schedule a copy of old buffer data.
        /// @param commandBuffer Command buffer to use for scheduling buffer copies.
        void ReallocateBuffers(GraphicsCommandBuffer* commandBuffer);

    private:
        /// @brief Free a range of sub mesh data
        struct SubMeshFreeRange
        {
            size_t start;
            size_t count;
        };

    private:
        /// @brief Growth factor for device buffers.
        static constexpr size_t BufferGrowthFactor = 2;

        GraphicsDevice* _graphicsDevice = nullptr;

        // -- Cache storage -- //
        std::unordered_map<AssetHandle<Mesh>, MeshId> _meshCache;
        std::vector<MeshId> _freeList;
        std::vector<SubMeshFreeRange> _subMeshFreeRanges;

        // -- Host side geometry storage -- //
        std::vector<uint32_t> _refCounts;
        std::vector<RenderMesh> _renderMeshes;
        std::vector<Shader::Mesh> _meshes;
        std::vector<bool> _meshDirtyFlags;
        std::vector<Shader::SubMesh> _subMeshes;
        std::vector<bool> _subMeshDirtyFlags;

        // -- Device side data -- //
        SizedGraphicsBuffer _meshBuffer;
        SizedGraphicsBuffer _subMeshBuffer;
    };
} // namespace Bonsai

#endif //BONSAI_GEOMETRY_CACHE_HPP
