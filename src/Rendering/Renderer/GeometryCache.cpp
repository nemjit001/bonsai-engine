#include "GeometryCache.hpp"

#include <Core/Logger.hpp>
#include "Rendering/Renderer/UploadPool.hpp"

namespace Bonsai
{
    GeometryCache::GeometryCache(GraphicsDevice* graphicsDevice)
        :
        _graphicsDevice(graphicsDevice)
    {
        //
    }

    std::optional<GeometryCache> GeometryCache::Create(GraphicsDevice* graphicsDevice)
    {
        if (graphicsDevice == nullptr) {
            return {};
        }

        return GeometryCache(graphicsDevice);
    }

    MeshId GeometryCache::AddMesh(AssetHandle<Mesh> const& mesh)
    {
        if (!mesh.IsValid()) {
            return INVALID_MESH_ID;
        }

        // Determine if mesh already exists
        auto const iter = _meshCache.find(mesh);
        if (iter != _meshCache.end())
        {
            MeshId const meshId = iter->second;
            _refCounts[meshId] += 1;
            return meshId;
        }

        // Get geometry data
        auto const meshAsset = mesh.Get();
        auto const& subMeshes = meshAsset->GetSubmeshes();
        size_t const subMeshCount = subMeshes.size();
        size_t const vertexBufferSize = sizeof(Vertex) * meshAsset->GetVertices().size();
        size_t const indexBufferSize = sizeof(uint32_t) * meshAsset->GetIndices().size();
        
        // Create mesh buffers
        GraphicsBufferDesc vertexBufferDesc{};
        vertexBufferDesc.heapType = GraphicsHeapType_Default;
        vertexBufferDesc.size = vertexBufferSize;
        vertexBufferDesc.usage = GraphicsBufferUsage_VertexBuffer | GraphicsBufferUsage_TransferDst;

        GraphicsBufferDesc indexBufferDesc{};
        indexBufferDesc.heapType = GraphicsHeapType_Default;
        indexBufferDesc.size = indexBufferSize;
        indexBufferDesc.usage = GraphicsBufferUsage_IndexBuffer | GraphicsBufferUsage_TransferDst;

        GraphicsHandle<GraphicsBuffer> vertexBuffer = _graphicsDevice->CreateBuffer(vertexBufferDesc);
        GraphicsHandle<GraphicsBuffer> indexBuffer = _graphicsDevice->CreateBuffer(indexBufferDesc);
        if (vertexBuffer == nullptr || indexBuffer == nullptr) {
            return INVALID_MESH_ID;
        }

        // Allocate mesh and sub mesh range
        MeshId const meshId = AllocateMeshId();
        RenderMesh& renderMesh = _renderMeshes[meshId];
        renderMesh.vertexBuffer = vertexBuffer;
        renderMesh.indexBuffer = indexBuffer;

        Shader::Mesh& meshData = _meshes[meshId];
        meshData.subMeshOffset = AllocateSubMeshRange(subMeshCount);
        meshData.subMeshCount = subMeshCount;

        for (size_t i = 0; i < subMeshCount; i++)
        {
            size_t const subMeshIdx = meshData.subMeshOffset + i;
            SubMesh const& subMesh = subMeshes[i];

            // Update sub-mesh data
            Shader::SubMesh& subMeshData = _subMeshes[subMeshIdx];
            subMeshData.materialId = Shader::UNUSED_RESOURCE_ID; // Set through update API
            subMeshData.vertexOffset = subMesh.vertexOffset;
            subMeshData.indexOffset = subMesh.indexOffset;
            subMeshData.vertexCount = subMesh.vertexCount;
            subMeshData.indexCount = subMesh.indexCount;

            // Mark sub-mesh as dirty
            _subMeshDirtyFlags[subMeshIdx] = true;
        }

        // Store mesh in mesh cache
        _meshCache.insert({ mesh, meshId });
        return meshId;
    }

    void GeometryCache::RemoveMesh(AssetHandle<Mesh> const& mesh)
    {
        auto const iter = _meshCache.find(mesh);
        if (iter == _meshCache.end()) {
            return;
        }

        MeshId const meshId = iter->second;
        if (_refCounts[meshId] == 0)
        {
            SPDLOG_WARN("Attempting to free mesh {} with refcount of 0!", meshId);
            return;
        }

        _refCounts[meshId] -= 1;
        if (_refCounts[meshId] == 0)
        {
            // Mark sub mesh range as free
            Shader::Mesh const& meshData = _meshes[meshId];
            FreeSubMeshRange(meshData.subMeshOffset, meshData.subMeshCount);

            // Free mesh
            FreeMeshId(meshId);
            _meshCache.erase(iter);
        }
    }

    void GeometryCache::SetSubMeshMaterialId(MeshId const& meshId, SubMeshId const& subMeshId, uint32_t materialId)
    {
        if (meshId >= _meshes.size()) {
            return;
        }

        Shader::Mesh const& mesh = _meshes[meshId];
        if (subMeshId >= mesh.subMeshCount) {
            return;
        }

        Shader::SubMesh& subMesh = _subMeshes[mesh.subMeshOffset + subMeshId];
        subMesh.materialId = materialId;
        _subMeshDirtyFlags[mesh.subMeshOffset + subMeshId] = true;
    }
    
    std::optional<RenderMesh> GeometryCache::GetRenderMesh(MeshId const& meshId) const
    {
        return _renderMeshes[meshId];
    }

    std::optional<SubMeshDrawRange> GeometryCache::GetSubMeshDrawRange(MeshId const& meshId, SubMeshId const& subMeshId) const
    {
        if (meshId >= _renderMeshes.size()) {
            return {};
        }

        Shader::Mesh const& mesh = _meshes[meshId];
        if (subMeshId >= mesh.subMeshCount) {
            return {};
        }

        Shader::SubMesh const& subMesh = _subMeshes[mesh.subMeshOffset + subMeshId];
        return SubMeshDrawRange{
            subMesh.vertexOffset,
            subMesh.indexOffset,
            subMesh.vertexCount,
            subMesh.indexCount,
        };
    }
    
    size_t GeometryCache::GetMeshBufferSize() const
    {
        return sizeof(Shader::Mesh) * _meshes.size();
    }
    
    size_t GeometryCache::GetSubMeshBufferSize() const
    {
        return sizeof(Shader::SubMesh) * _subMeshes.size();
    }
    
    void GeometryCache::UploadMeshData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer)
    {
        // Reallocate mesh buffers
        ReallocateBuffers(commandBuffer);

        // Allocate render mesh buffers
        for (auto const& [ meshHandle, meshId ] : _meshCache)
        {
            // Skip non-dirty meshes
            if (!_meshDirtyFlags[meshId]) {
                continue;
            }

            // Get geometry data
            auto mesh = meshHandle.Get();
            auto const& vertices = meshHandle->GetVertices();
            auto const& indices = meshHandle->GetIndices();
            size_t const vertexBufferSize = sizeof(Vertex) * vertices.size();
            size_t const indexBufferSize = sizeof(uint32_t) * indices.size();

            // Allocate render mesh buffers
            RenderMesh const& renderMesh = _renderMeshes[meshId];
            if (renderMesh.vertexBuffer == nullptr || renderMesh.indexBuffer == nullptr)
            {
                SPDLOG_WARN("Invalid render mesh encountered: vertex or index buffer is null!");
                continue;
            }

            // Upload geometry data to render mesh buffers
            if (!uploadPool.UploadToBuffer(commandBuffer, renderMesh.vertexBuffer.Get(), vertices.data(), vertexBufferSize, 0)
                || !uploadPool.UploadToBuffer(commandBuffer, renderMesh.indexBuffer.Get(), indices.data(), indexBufferSize, 0)
            )
            {
                SPDLOG_WARN("Could not upload geometry data for mesh id {} this frame!", meshId);
                break;
            }

            // Upload mesh data
            Shader::Mesh const& meshData = _meshes[meshId];
            size_t const meshDataOffset = sizeof(Shader::Mesh) * meshId;
            if (!uploadPool.UploadToBuffer(commandBuffer, _meshBuffer.buffer.Get(), &meshData, sizeof(Shader::Mesh), meshDataOffset))
            {
                SPDLOG_WARN("Could not upload mesh data for mesh id {} this frame!", meshId);
                break;
            }

            // Mark mesh as no longer dirty
            _meshDirtyFlags[meshId] = false;
        }

        size_t const subMeshCount = _subMeshes.size();
        for (size_t i = 0; i < subMeshCount; i++)
        {
            // Skip non-dirty sub-meshes
            if (!_subMeshDirtyFlags[i]) {
                continue;
            }

            // Upload sub-mesh data
            // TODO(nemjit001): amortize copy regions by copying adjacent dirty regions in 1 command
            Shader::SubMesh const& subMeshData = _subMeshes[i];
            size_t const subMeshDataOffset = sizeof(Shader::SubMesh) * i;
            if (!uploadPool.UploadToBuffer(commandBuffer, _subMeshBuffer.buffer.Get(), &subMeshData, sizeof(Shader::SubMesh), subMeshDataOffset))
            {
                SPDLOG_WARN("Could not upload sub-mesh data for mesh id {} this frame!", i);
                break;
            }

            // Mark sub-mesh as no longer dirty
            _subMeshDirtyFlags[i] = false;
        }
    }

    void GeometryCache::Clear()
    {
        // Clear cache storage
        _meshCache.clear();
        _freeList.clear();
        _subMeshFreeRanges.clear();

        // Clear host side data
        _refCounts.clear();
        _renderMeshes.clear();
        _meshes.clear();
        _meshDirtyFlags.clear();
        _subMeshes.clear();
        _subMeshDirtyFlags.clear();

        // Release device side data
        _meshBuffer.buffer.Reset();
        _subMeshBuffer.buffer.Reset();
    }

    MeshId GeometryCache::AllocateMeshId()
    {
        if (!_freeList.empty())
        {
            MeshId const meshId = _freeList.back();
            _freeList.pop_back();
            _refCounts[meshId] = 1;
            _meshDirtyFlags[meshId] = true;
            return meshId;
        }

        MeshId const meshId = static_cast<MeshId>(_renderMeshes.size());
        _refCounts.emplace_back(1);
        _renderMeshes.emplace_back();
        _meshes.emplace_back();
        _meshDirtyFlags.emplace_back(true);
        return meshId;
    }

    size_t GeometryCache::AllocateSubMeshRange(size_t subMeshCount)
    {
        // Try to find a free-range that satisfies the sub-mesh count
        for (size_t i = 0; i < _subMeshFreeRanges.size(); i++)
        {
            // Check if free-range satisfies request
            SubMeshFreeRange const& freeRange = _subMeshFreeRanges[i];
            if (freeRange.count < subMeshCount) {
                continue;
            }

            // Get start of free-range and split block
            size_t const subMeshOffset = freeRange.start;
            size_t const leftOverCount = freeRange.count - subMeshCount;
            if (leftOverCount > 0)
            {
                // Update the block
                SubMeshFreeRange& updatedRange = _subMeshFreeRanges[i];
                updatedRange.start = freeRange.start + subMeshCount;
                updatedRange.count = leftOverCount;
            }
            else
            {
                // Remove the block from the free-range list
                auto iter = _subMeshFreeRanges.begin();
                std::advance(iter, i);
                _subMeshFreeRanges.erase(iter);
            }

            return subMeshOffset;
        }

        // Allocate a new range of sub-meshes
        size_t const subMeshOffset = _subMeshes.size();
        _subMeshes.resize(_subMeshes.size() + subMeshCount);
        _subMeshDirtyFlags.resize(_subMeshes.size());
        return subMeshOffset;
    }

    void GeometryCache::FreeMeshId(MeshId const& meshId)
    {
        if (meshId >= _renderMeshes.size()) {
            return;
        }

        // Release render mesh buffers
        RenderMesh& renderMesh = _renderMeshes[meshId];
        renderMesh.vertexBuffer.Reset();
        renderMesh.indexBuffer.Reset();

        // Clear mesh data
        _meshes[meshId] = Shader::Mesh{};

        _freeList.push_back(meshId);
    }

    void GeometryCache::FreeSubMeshRange(size_t subMeshOffset, size_t subMeshCount)
    {
        // Mark range as free and sort
        _subMeshFreeRanges.push_back(SubMeshFreeRange{ subMeshOffset, subMeshCount });
        std::sort(_subMeshFreeRanges.begin(), _subMeshFreeRanges.end(), [](SubMeshFreeRange const& rhs, SubMeshFreeRange const& lhs) {
            return rhs.start < lhs.start;
        });

        // Merge adjacent free ranges
        while (true)
        {
            // Find next merge possibility
            bool foundMerge = false;
            size_t const freeRangeCount = _subMeshFreeRanges.size();
            for (size_t i = 0; i < freeRangeCount - 1; i++)
            {
                SubMeshFreeRange& current = _subMeshFreeRanges[i];
                SubMeshFreeRange const& next = _subMeshFreeRanges[i + 1];

                // Merge adjacent blocks and erase next block
                if (current.start + current.count == next.start)
                {
                    foundMerge = true;
                    current.count += next.count;
                    _subMeshFreeRanges.erase(_subMeshFreeRanges.begin() + i);
                    break; // Iterators invalidated, have to break
                }
            }

            // Stop searching if no merges are possible
            if (!foundMerge) {
                break;
            }
        };
    }

    void GeometryCache::ReallocateBuffers(GraphicsCommandBuffer* commandBuffer)
    {
        // Reallocate mesh buffer
        size_t const requiredMeshBufferSize = GetMeshBufferSize();
        if (requiredMeshBufferSize > _meshBuffer.size || _meshBuffer.buffer == nullptr)
        {
            size_t const targetSize = std::max(requiredMeshBufferSize, BufferGrowthFactor * _meshBuffer.size);
            GraphicsBufferDesc meshBufferDesc{};
            meshBufferDesc.heapType = GraphicsHeapType_Default;
            meshBufferDesc.size = std::max(targetSize, sizeof(Shader::Mesh)); // Avoid zero sized buffers by allocating at least 1 entry
            meshBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferSrc | GraphicsBufferUsage_TransferDst;

            // Create buffer and copy over old data
            GraphicsHandle<GraphicsBuffer> newMeshBuffer = _graphicsDevice->CreateBuffer(meshBufferDesc);
            if (_meshBuffer.buffer != nullptr) {
                commandBuffer->CopyBufferToBuffer(_meshBuffer.buffer.Get(), newMeshBuffer.Get(), _meshBuffer.size, 0, 0);
            }

            // Set new buffer data
            _meshBuffer.buffer = newMeshBuffer;
            _meshBuffer.size = meshBufferDesc.size;
        }

        // Reallocate sub-mesh buffer
        size_t const requiredSubMeshBufferSize = GetSubMeshBufferSize();
        if (requiredSubMeshBufferSize > _subMeshBuffer.size || _subMeshBuffer.buffer == nullptr)
        {
            size_t const targetSize = std::max(requiredSubMeshBufferSize, BufferGrowthFactor * _subMeshBuffer.size);
            GraphicsBufferDesc subMeshBufferDesc{};
            subMeshBufferDesc.heapType = GraphicsHeapType_Default;
            subMeshBufferDesc.size = std::max(targetSize, sizeof(Shader::SubMesh)); // Avoid zero sized buffers by allocating at least 1 entry
            subMeshBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferSrc | GraphicsBufferUsage_TransferDst;

            // Create buffer and copy over old data
            GraphicsHandle<GraphicsBuffer> newSubMeshBuffer = _graphicsDevice->CreateBuffer(subMeshBufferDesc);
            if (_subMeshBuffer.buffer != nullptr) {
                commandBuffer->CopyBufferToBuffer(_subMeshBuffer.buffer.Get(), newSubMeshBuffer.Get(), _subMeshBuffer.size, 0, 0);
            }

            // Set new buffer data
            _subMeshBuffer.buffer = newSubMeshBuffer;
            _subMeshBuffer.size = subMeshBufferDesc.size;
        }
    }
} // namespace Bonsai
