#include "GeometryCache.hpp"

#include <Core/Logger.hpp>
#include <Core/Memory.hpp>

namespace Bonsai
{
    MeshId GeometryCache::AddMesh(AssetHandle<Mesh> const& mesh)
    {
        // Check if mesh is valid
        if (!mesh.IsValid()) {
            return INVALID_MESH_ID;
        }

        // Check if mesh is already stored
        if (HasMesh(mesh))
        {
            // Increment refcount and return mesh id
            CacheEntry& entry = _geometryCache.at(mesh);
            entry.refCount += 1;
            return entry.meshId;
        }

        // Get mesh sub-mesh info
        auto const& subMeshes = mesh->GetSubmeshes();
        auto const& materials = mesh->GetMaterials();
        size_t const subMeshCount = subMeshes.size();
        size_t const materialCount = materials.size();

        // Get mesh and sub-mesh ids
        MeshId const meshId = AssignMeshId(mesh);
        SubMeshId const subMeshOffset = GetFreeSubMeshRange(subMeshCount);

        // Set up render mesh
        RenderMesh& renderMesh = _renderMeshes[meshId];
        renderMesh.vertexCount = static_cast<uint32_t>(mesh->GetVertices().size());
        renderMesh.indexCount = static_cast<uint32_t>(mesh->GetIndices().size());
        renderMesh.vertexBuffer = nullptr;
        renderMesh.indexBuffer = nullptr;

        // Store mesh data
        Shader::Mesh& meshData = _meshData[meshId];
        meshData.subMeshOffset = subMeshOffset;
        meshData.subMeshCount = static_cast<uint32_t>(subMeshCount);
        meshData.materialOffset = Shader::UNUSED_RESOURCE_ID; // Material offsets are written/updated by the material cache
        meshData.materialCount = static_cast<uint32_t>(materialCount);

        // Store sub-mesh data
        for (size_t i = 0; i < subMeshCount; i++)
        {
            Shader::SubMesh& subMeshData = _subMeshData[subMeshOffset + i];
            subMeshData.materialId = subMeshes[i].materialId;
            subMeshData.vertexOffset = subMeshes[i].vertexOffset;
            subMeshData.indexOffset = subMeshes[i].indexOffset;
            subMeshData.vertexCount = subMeshes[i].vertexCount;
            subMeshData.indexCount = subMeshes[i].indexCount;
        }

        return meshId;
    }

    void GeometryCache::RemoveMesh(AssetHandle<Mesh> const& mesh)
    {
        auto const iter = _geometryCache.find(mesh);
        if (iter == _geometryCache.end()) {
            return;
        }

        // Decrement refcount and remove cache entry if it reaches 0
        CacheEntry& entry = iter->second;
        entry.refCount -= 1;
        if (entry.refCount == 0)
        {
            // Release render mesh device buffers
            RenderMesh& renderMesh = _renderMeshes[entry.meshId];
            renderMesh.vertexBuffer.Reset();
            renderMesh.indexBuffer.Reset();

            // Remove sub-meshes
            Shader::Mesh const& meshData = _meshData[entry.meshId];
            RemoveSubMeshes(meshData.subMeshOffset, meshData.subMeshCount);

            // Mark mesh id as free and erase mesh from geometry cache
            _meshFreeList.push_back(entry.meshId);
            _geometryCache.erase(mesh);
        }
    }

    bool GeometryCache::HasMesh(AssetHandle<Mesh> const& mesh)
    {
        return _geometryCache.find(mesh) != _geometryCache.end();
    }

    MeshId GeometryCache::GetMeshId(AssetHandle<Mesh> const& mesh) const
    {
        auto const iter = _geometryCache.find(mesh);
        if (iter == _geometryCache.end()) {
            return INVALID_MESH_ID;
        }

        CacheEntry const& entry = iter->second;
        return entry.meshId;
    }
    
    std::optional<RenderMesh> GeometryCache::GetRenderMesh(AssetHandle<Mesh> const& mesh) const
    {
        auto const iter = _geometryCache.find(mesh);
        if (iter == _geometryCache.end()) {
            return {};
        }

        CacheEntry const& entry = iter->second;
        return _renderMeshes[entry.meshId];
    }

    std::optional<SubMeshDrawRange> GeometryCache::GetSubMeshDrawRange(AssetHandle<Mesh> const& mesh, SubMeshId subMeshId) const
    {
        auto const iter = _geometryCache.find(mesh);
        if (iter == _geometryCache.end()) {
            return {}; // Mesh does not exist in cache
        }

        CacheEntry const& entry = iter->second;
        Shader::Mesh const& meshData = _meshData[entry.meshId];
        if (subMeshId >= meshData.subMeshCount) {
            return {}; // Out of range for sub mesh list
        }

        // Return sub mesh range
        Shader::SubMesh const& subMeshData = _subMeshData[meshData.subMeshOffset + subMeshId];
        return SubMeshDrawRange{
            subMeshData.vertexOffset,
            subMeshData.indexOffset,
            subMeshData.vertexCount,
            subMeshData.indexCount,
        };
    }
    
    size_t GeometryCache::GetMeshBufferSize() const
    {
        return sizeof(Shader::Mesh) * _meshData.size();
    }
    
    size_t GeometryCache::GetSubMeshBufferSize() const
    {
        return sizeof(Shader::SubMesh) * _subMeshData.size();
    }

    void GeometryCache::UpdateMeshBufferSizes(GraphicsDevice* graphicsDevice)
    {
        // Create render mesh buffers
        for (auto const& [ mesh, entry ] : _geometryCache)
        {
            // Get mesh buffers
            auto const& vertices = mesh->GetVertices();
            auto const& indices = mesh->GetIndices();

            size_t const vertexBufferSize = sizeof(Vertex) * vertices.size();
            size_t const indexBufferSize = sizeof(uint32_t) * indices.size();

            // Create render mesh buffers if they don't exist
            RenderMesh& renderMesh = _renderMeshes[entry.meshId];
            if (renderMesh.vertexBuffer == nullptr || renderMesh.indexBuffer == nullptr)
            {
                GraphicsBufferDesc vertexBufferDesc{};
                vertexBufferDesc.heapType = GraphicsHeapType_Default;
                vertexBufferDesc.size = vertexBufferSize;
                vertexBufferDesc.usage = GraphicsBufferUsage_VertexBuffer | GraphicsBufferUsage_TransferDst;

                GraphicsBufferDesc indexBufferDesc{};
                indexBufferDesc.heapType = GraphicsHeapType_Default;
                indexBufferDesc.size = indexBufferSize;
                indexBufferDesc.usage = GraphicsBufferUsage_IndexBuffer | GraphicsBufferUsage_TransferDst;

                renderMesh.vertexBuffer = graphicsDevice->CreateBuffer(vertexBufferDesc);
                renderMesh.indexBuffer = graphicsDevice->CreateBuffer(indexBufferDesc);
                SPDLOG_TRACE("Allocated mesh buffers for mesh {} (vertex buffer size: {} MiB | index buffer size: {} MiB)",
                    entry.meshId,
                    BONSAI_BYTES_TO_MiB(vertexBufferSize),
                    BONSAI_BYTES_TO_MiB(indexBufferSize)
                );
            }
        }

        size_t const meshBufferSize = GetMeshBufferSize();
        if (meshBufferSize > _meshBuffer.size)
        {
            GraphicsBufferDesc meshBufferDesc{};
            meshBufferDesc.heapType = GraphicsHeapType_Default;
            meshBufferDesc.size = std::max(meshBufferSize, sizeof(Shader::Mesh)); // Ensure at least 1 entry to avoid null buffers
            meshBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferDst;

            _meshBuffer.buffer = graphicsDevice->CreateBuffer(meshBufferDesc);
            _meshBuffer.size = meshBufferDesc.size;
        }

        size_t const subMeshBufferSize = GetSubMeshBufferSize();
        if (subMeshBufferSize > _subMeshBuffer.size)
        {
            GraphicsBufferDesc subMeshBufferDesc{};
            subMeshBufferDesc.heapType = GraphicsHeapType_Default;
            subMeshBufferDesc.size = std::max(subMeshBufferSize, sizeof(Shader::SubMesh)); // Ensure at least 1 entry to avoid null buffers
            subMeshBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferDst;

            _subMeshBuffer.buffer = graphicsDevice->CreateBuffer(subMeshBufferDesc);
            _subMeshBuffer.size = subMeshBufferDesc.size;
        }
    }
    
    void GeometryCache::UploadMeshData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer)
    {
        for (auto const& [ meshHandle, entry ] : _geometryCache)
        {
            // Skip uploading meshes that have not changed
            auto mesh = meshHandle.Get();
            if (!mesh->GetDirtyFlag()) {
                continue;
            }
            
            // Check if render mesh is ready for upload
            RenderMesh const& renderMesh = _renderMeshes[entry.meshId];
            if (renderMesh.vertexBuffer == nullptr || renderMesh.indexBuffer == nullptr) {
                continue;
            }

            // Get mesh geometry buffers
            auto const& vertices = mesh->GetVertices();
            auto const& indices = mesh->GetIndices();
            size_t const vertexBufferSize = sizeof(Vertex) * vertices.size();
            size_t const indexBufferSize = sizeof(uint32_t) * indices.size();

            // Upload mesh geometry
            uploadPool.UploadToBuffer(commandBuffer, renderMesh.vertexBuffer.Get(), vertices.data(), vertexBufferSize, 0);
            uploadPool.UploadToBuffer(commandBuffer, renderMesh.indexBuffer.Get(), indices.data(), indexBufferSize, 0);

            // Upload updated mesh ranges
            Shader::Mesh const& meshData = _meshData[entry.meshId];
            size_t const meshDataOffset = sizeof(Shader::Mesh) * entry.meshId;
            size_t const subMeshDataOffset = sizeof(Shader::SubMesh) * meshData.subMeshOffset;
            size_t const subMeshCopySize = sizeof(Shader::SubMesh) * meshData.subMeshCount;
            uploadPool.UploadToBuffer(commandBuffer, _meshBuffer.buffer.Get(), _meshData.data(), sizeof(Shader::Mesh), meshDataOffset);
            uploadPool.UploadToBuffer(commandBuffer, _subMeshBuffer.buffer.Get(), _subMeshData.data(),  subMeshCopySize, subMeshDataOffset);

            // Finished with host-side mesh upload!
            mesh->SetDirtyFlag(false);
        }
    }

    void GeometryCache::Clear()
    {
        // Clear mesh mappings
        _geometryCache.clear();
        _renderMeshes.clear();

        // Clear host side data
        _meshData.clear();
        _subMeshData.clear();

        // Release device side data
        _meshBuffer.buffer.Reset();
        _subMeshBuffer.buffer.Reset();
    }

    MeshId GeometryCache::AssignMeshId(AssetHandle<Mesh> const& mesh)
    {
        if (!_meshFreeList.empty())
        {
            MeshId const meshId = _meshFreeList.back();
            CacheEntry const entry{ /*refCount*/ 1, meshId };
            _meshFreeList.pop_back();
            _geometryCache.insert({ mesh, entry });
            return meshId;
        }
        
        MeshId const meshId = _maxMeshId;
        CacheEntry const entry{ /*refCount*/ 1, meshId };
        _geometryCache.insert({ mesh, entry });
        _maxMeshId += 1;

        _renderMeshes.resize(_maxMeshId);
        _meshData.resize(_maxMeshId);
        return meshId;
    }

    SubMeshId GeometryCache::GetFreeSubMeshRange(size_t subMeshCount)
    {
        // Find first-fit range for storing sub-meshes
        for (auto& range : _subMeshFreeList)
        {
            // Check if sub-mesh count fits into range
            if (range.count >= subMeshCount)
            {
                // Get sub-mesh offset and leftover count
                SubMeshId const subMeshOffset = range.startOffset;
                size_t const leftOverCount = range.count - subMeshCount;
                if (leftOverCount > 0)
                {
                    // Store still free range back at original location
                    SubMeshFreeRange splitRange{};
                    splitRange.startOffset = static_cast<SubMeshId>(range.startOffset + subMeshCount);
                    splitRange.count = leftOverCount;

                    range = splitRange;
                }

                return subMeshOffset;
            }
        }

        // Fall back to reallocating enough space
        SubMeshId const subMeshOffset = static_cast<SubMeshId>(_subMeshData.size());
        _subMeshData.resize(_subMeshData.size() + subMeshCount);
        return subMeshOffset;
    }

    void GeometryCache::RemoveSubMeshes(SubMeshId offset, size_t subMeshCount)
    {
        _subMeshFreeList.push_back(SubMeshFreeRange{ offset, subMeshCount });
        CompactSubMeshFreeList();
    }

    void GeometryCache::CompactSubMeshFreeList()
    {
        // Sort free list by start offsets
        std::sort(
            _subMeshFreeList.begin(),
            _subMeshFreeList.end(),
            [](SubMeshFreeRange const& a, SubMeshFreeRange const& b) {
                return a.startOffset < b.startOffset;
            }
        );

        // Merge adjacent free ranges until no ranges can be merged anymore
        while (true)
        {
            bool hasMergedRanges = false;
            size_t const freeRangeCount = _subMeshFreeList.size();
            for (size_t i = 0; i < freeRangeCount - 1; i++)
            {
                // Get neighboring ranges
                SubMeshFreeRange const& current = _subMeshFreeList[i];
                SubMeshFreeRange const& next = _subMeshFreeList[i + 1];

                // Merge adjacent ranges
                if ((current.startOffset + current.count) == next.startOffset) {
                    SubMeshFreeRange merged{};
                    merged.startOffset = current.startOffset;
                    merged.count = current.count + next.count;

                    _subMeshFreeList[i] = merged; // Store merged range
                    _subMeshFreeList.erase(_subMeshFreeList.begin() + i + 1); // Erase next range
                    hasMergedRanges = true;
                    break; // Break because of iterator invalidation
                }
            }

            if (!hasMergedRanges) {
                break;
            }
        }
    }
} // namespace Bonsai
