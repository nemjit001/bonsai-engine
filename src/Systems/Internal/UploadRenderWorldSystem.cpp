#include "UploadRenderWorldSystem.hpp"

#include <cassert>
#include <Core/Logger.hpp>
#include <Gfx/GraphicsDevice.hpp>
#include "Renderer/RenderManager.hpp"

namespace Bonsai
{
    UploadRenderWorldSystem::UploadRenderWorldSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager),
        _sceneDataUploadBuffer()
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    UploadRenderWorldSystem::~UploadRenderWorldSystem()
    {
        // Destroy upload buffer
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();
        graphicsDevice->DestroyBuffer(_sceneDataUploadBuffer.buffer);
    }

    void UploadRenderWorldSystem::Run([[maybe_unused]] double deltaTime, [[maybe_unused]] entt::registry& registry)
    {
        RenderWorld& renderWorld = _renderManager->GetRenderWorld();
        UploadGeometry(renderWorld);
        UploadSceneData(renderWorld);
    }

    void UploadRenderWorldSystem::UploadGeometry(RenderWorld& renderWorld)
    {
        // Get graphics device
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();

        // Calculate required upload buffer size
        size_t requiredUploadBufferSize = 0;
        for (auto const& [ meshHandle, meshId ] : renderWorld.geometryCache)
        {
            // Only update dirty meshes
            auto const mesh = meshHandle.Get();
            if (!mesh->GetDirtyFlag()) {
                continue;
            }

            // Get render mesh
            RenderMesh& renderMesh = renderWorld.renderMeshes[meshId];

            // Calculate mesh buffer sizes
            auto const& vertices = mesh->GetVertices();
            auto const& indices = mesh->GetIndices();
            size_t const vertexBufferSize = sizeof(Vertex) * vertices.size();
            size_t const indexBufferSize = sizeof(uint32_t) * indices.size();
            requiredUploadBufferSize += vertexBufferSize + indexBufferSize;

            // Recreate mesh buffers
            GraphicsBufferDesc vertexBufferDesc{};
            vertexBufferDesc.heapType = GraphicsHeapType_Default;
            vertexBufferDesc.size = vertexBufferSize;
            vertexBufferDesc.usage = GraphicsBufferUsage_VertexBuffer | GraphicsBufferUsage_TransferDst;

            GraphicsBufferDesc indexBufferDesc{};
            indexBufferDesc.heapType = GraphicsHeapType_Default;
            indexBufferDesc.size = indexBufferSize;
            indexBufferDesc.usage = GraphicsBufferUsage_IndexBuffer | GraphicsBufferUsage_TransferDst;

            graphicsDevice->DestroyBuffer(renderMesh.vertexBuffer);
            graphicsDevice->DestroyBuffer(renderMesh.indexBuffer);
            renderMesh.vertexBuffer = graphicsDevice->CreateBuffer(vertexBufferDesc);
            renderMesh.indexBuffer = graphicsDevice->CreateBuffer(indexBufferDesc);
        }

        // Check if upload is required
        if (requiredUploadBufferSize == 0) {
            return;
        }

        // Create upload buffer
        GraphicsBufferDesc uploadBufferDesc{};
        uploadBufferDesc.heapType = GraphicsHeapType_Upload;
        uploadBufferDesc.size = requiredUploadBufferSize;
        uploadBufferDesc.usage = GraphicsBufferUsage_TransferSrc;

        GraphicsBuffer* uploadBuffer = graphicsDevice->CreateBuffer(uploadBufferDesc);

        // Record geometry upload transfer batch
        TransferBatch* geometryUploadBatch = graphicsDevice->StartTransferBatch();
        GraphicsCommandBuffer* uploadCommandBuffer = graphicsDevice->BeginCommandBuffer();
        size_t uploadBufferPointer = 0;
        for (auto const& [ meshHandle, meshId ] : renderWorld.geometryCache)
        {
            // Only update dirty meshes
            auto const mesh = meshHandle.Get();
            if (!mesh->GetDirtyFlag()) {
                continue;
            }

            // Get mesh data
            RenderMesh const& renderMesh = renderWorld.renderMeshes[meshId];

            // Get mesh buffers
            auto const& vertices = mesh->GetVertices();
            auto const& indices = mesh->GetIndices();
            size_t const vertexBufferSize = sizeof(Vertex) * vertices.size();
            size_t const indexBufferSize = sizeof(uint32_t) * indices.size();

            // Copy data to upload buffer
            size_t const vertexBufferOffset = uploadBufferPointer;
            graphicsDevice->CopyToBuffer(uploadBuffer, vertices.data(), vertexBufferSize, uploadBufferPointer);
            uploadBufferPointer += vertexBufferSize;

            size_t const indexBufferOffset = uploadBufferPointer;
            graphicsDevice->CopyToBuffer(uploadBuffer, indices.data(), indexBufferSize, uploadBufferPointer);
            uploadBufferPointer += indexBufferSize;

            // Copy data to mesh and scene buffers
            uploadCommandBuffer->CopyBufferToBuffer(uploadBuffer, renderMesh.vertexBuffer, vertexBufferSize, vertexBufferOffset, 0);
            uploadCommandBuffer->CopyBufferToBuffer(uploadBuffer, renderMesh.indexBuffer, indexBufferSize, indexBufferOffset, 0);

            // Clear dirty flag for uploaded mesh
            mesh->SetDirtyFlag(false);
        }

        graphicsDevice->SubmitTransferCommands(geometryUploadBatch, uploadCommandBuffer);
        graphicsDevice->SubmitTransferBatch(geometryUploadBatch);
        graphicsDevice->WaitForTransferBatch(geometryUploadBatch);
        graphicsDevice->DestroyBuffer(uploadBuffer);
    }

    void UploadRenderWorldSystem::UploadSceneData(RenderWorld& renderWorld)
    {
        // Get graphics device
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();

        // Get frames in flight and active frame
        uint32_t const framesInFlight = _renderManager->GetFramesInFlight();
        uint32_t const frameInFlightIdx = _renderManager->GetActiveFrameId() % framesInFlight;

        // Calculate required buffer sizes
        size_t const meshBufferSize = sizeof(Shader::Mesh) * renderWorld.meshes.size();
        size_t const subMeshBufferSize = sizeof(Shader::SubMesh) * renderWorld.subMeshes.size();
        size_t const materialBufferSize = sizeof(Shader::Material) * renderWorld.materials.size();
        size_t const cameraBufferSize = sizeof(Shader::Camera) * renderWorld.cameras.size();
        size_t const renderObjectBufferSize = sizeof(Shader::RenderObject) * renderWorld.renderObjects.size();
        size_t const requiredUploadBufferSize = meshBufferSize + subMeshBufferSize + materialBufferSize + cameraBufferSize + renderObjectBufferSize;

        // Reallocate scene buffers if needed
        {
            if (meshBufferSize > renderWorld.meshBuffer.size || renderWorld.meshBuffer.buffer == nullptr)
            {
                GraphicsBufferDesc meshBufferDesc{};
                meshBufferDesc.heapType = GraphicsHeapType_Default;
                meshBufferDesc.size = std::max(meshBufferSize, sizeof(Shader::Mesh));
                meshBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferDst;

                graphicsDevice->DestroyBuffer(renderWorld.meshBuffer.buffer);
                renderWorld.meshBuffer.buffer = graphicsDevice->CreateBuffer(meshBufferDesc);
                renderWorld.meshBuffer.size = meshBufferDesc.size;
            }

            if (subMeshBufferSize > renderWorld.subMeshBuffer.size || renderWorld.subMeshBuffer.buffer == nullptr)
            {
                GraphicsBufferDesc subMeshBufferDesc{};
                subMeshBufferDesc.heapType = GraphicsHeapType_Default;
                subMeshBufferDesc.size = std::max(subMeshBufferSize, sizeof(Shader::SubMesh));
                subMeshBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferDst;

                graphicsDevice->DestroyBuffer(renderWorld.subMeshBuffer.buffer);
                renderWorld.subMeshBuffer.buffer = graphicsDevice->CreateBuffer(subMeshBufferDesc);
                renderWorld.subMeshBuffer.size = subMeshBufferDesc.size;
            }

            if (materialBufferSize > renderWorld.materialBuffer.size || renderWorld.materialBuffer.buffer == nullptr)
            {
                GraphicsBufferDesc materialBufferDesc{};
                materialBufferDesc.heapType = GraphicsHeapType_Default;
                materialBufferDesc.size = std::max(materialBufferSize, sizeof(Shader::Material));
                materialBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferDst;

                graphicsDevice->DestroyBuffer(renderWorld.materialBuffer.buffer);
                renderWorld.materialBuffer.buffer = graphicsDevice->CreateBuffer(materialBufferDesc);
                renderWorld.materialBuffer.size = materialBufferDesc.size;
            }

            // Adjust buffer sizes to account for frame buffering
            size_t const requiredCameraBufferSize = cameraBufferSize * framesInFlight;
            size_t const requiredRenderObjectBufferSize = renderObjectBufferSize * framesInFlight;

            if (requiredCameraBufferSize > renderWorld.cameraBuffer.size || renderWorld.cameraBuffer.buffer == nullptr)
            {
                GraphicsBufferDesc cameraBufferDesc{};
                cameraBufferDesc.heapType = GraphicsHeapType_Default;
                cameraBufferDesc.size = std::max(requiredCameraBufferSize, sizeof(Shader::Camera)); // Ensure at least 1 entry to avoid null buffers
                cameraBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferDst;

                graphicsDevice->DestroyBuffer(renderWorld.cameraBuffer.buffer);
                renderWorld.cameraBuffer.buffer = graphicsDevice->CreateBuffer(cameraBufferDesc);
                renderWorld.cameraBuffer.size = cameraBufferDesc.size;
            }

            if (requiredRenderObjectBufferSize > renderWorld.renderObjectBuffer.size || renderWorld.renderObjectBuffer.buffer == nullptr)
            {
                GraphicsBufferDesc renderObjectBufferDesc{};
                renderObjectBufferDesc.heapType = GraphicsHeapType_Default;
                renderObjectBufferDesc.size = std::max(requiredRenderObjectBufferSize, sizeof(Shader::RenderObject)); // Ensure at least 1 entry to avoid null buffers
                renderObjectBufferDesc.usage = GraphicsBufferUsage_StorageBuffer | GraphicsBufferUsage_TransferDst;

                graphicsDevice->DestroyBuffer(renderWorld.renderObjectBuffer.buffer);
                renderWorld.renderObjectBuffer.buffer = graphicsDevice->CreateBuffer(renderObjectBufferDesc);
                renderWorld.renderObjectBuffer.size = renderObjectBufferDesc.size;
            }
        }
        
        // Reallocate upload buffer if needed
        if (requiredUploadBufferSize > _sceneDataUploadBuffer.size)
        {
            // Fixed increment size calculation
            size_t const nextUploadBufferSize = (requiredUploadBufferSize / UploadBufferIncrementSize + 1) * UploadBufferIncrementSize;

            // Create upload buffer
            GraphicsBufferDesc uploadBufferDesc{};
            uploadBufferDesc.heapType = GraphicsHeapType_Upload;
            uploadBufferDesc.size = nextUploadBufferSize;
            uploadBufferDesc.usage = GraphicsBufferUsage_TransferSrc;

            graphicsDevice->DestroyBuffer(_sceneDataUploadBuffer.buffer);
            _sceneDataUploadBuffer.buffer = graphicsDevice->CreateBuffer(uploadBufferDesc);
            _sceneDataUploadBuffer.size = nextUploadBufferSize;
            SPDLOG_TRACE("Reallocated upload buffer (required: {} bytes | allocated: {} bytes)", requiredUploadBufferSize, nextUploadBufferSize);
        }

        // Record scene data upload transfer batch
        {
            TransferBatch* sceneUploadBatch = graphicsDevice->StartTransferBatch();
            GraphicsCommandBuffer* uploadCommandBuffer = graphicsDevice->BeginCommandBuffer();
            size_t uploadBufferPointer = 0;

            if (meshBufferSize > 0)
            {
                graphicsDevice->CopyToBuffer(_sceneDataUploadBuffer.buffer, renderWorld.meshes.data(), meshBufferSize, uploadBufferPointer);
                uploadCommandBuffer->CopyBufferToBuffer(_sceneDataUploadBuffer.buffer, renderWorld.meshBuffer.buffer, meshBufferSize, uploadBufferPointer, 0);
                uploadBufferPointer += meshBufferSize;
            }

            if (subMeshBufferSize > 0)
            {
                graphicsDevice->CopyToBuffer(_sceneDataUploadBuffer.buffer, renderWorld.subMeshes.data(), subMeshBufferSize, uploadBufferPointer);
                uploadCommandBuffer->CopyBufferToBuffer(_sceneDataUploadBuffer.buffer, renderWorld.subMeshBuffer.buffer, subMeshBufferSize, uploadBufferPointer, 0);
                uploadBufferPointer += subMeshBufferSize;
            }

            if (materialBufferSize > 0)
            {
                graphicsDevice->CopyToBuffer(_sceneDataUploadBuffer.buffer, renderWorld.materials.data(), materialBufferSize, uploadBufferPointer);
                uploadCommandBuffer->CopyBufferToBuffer(_sceneDataUploadBuffer.buffer, renderWorld.materialBuffer.buffer, materialBufferSize, uploadBufferPointer, 0);
                uploadBufferPointer += materialBufferSize;
            }

            if (cameraBufferSize > 0)
            {
                // Calculate buffer offset based on frame in flight index
                size_t const cameraBufferOffset = cameraBufferSize * frameInFlightIdx;

                graphicsDevice->CopyToBuffer(_sceneDataUploadBuffer.buffer, renderWorld.cameras.data(), cameraBufferSize, uploadBufferPointer);
                uploadCommandBuffer->CopyBufferToBuffer(_sceneDataUploadBuffer.buffer, renderWorld.cameraBuffer.buffer, cameraBufferSize, uploadBufferPointer, cameraBufferOffset);
                uploadBufferPointer += cameraBufferSize;
            }

            if (renderObjectBufferSize > 0)
            {
                // Calculate buffer offset based on frame in flight index
                size_t const renderObjectBufferOffset = renderObjectBufferSize * frameInFlightIdx;

                graphicsDevice->CopyToBuffer(_sceneDataUploadBuffer.buffer, renderWorld.renderObjects.data(), renderObjectBufferSize, uploadBufferPointer);
                uploadCommandBuffer->CopyBufferToBuffer(_sceneDataUploadBuffer.buffer, renderWorld.renderObjectBuffer.buffer, renderObjectBufferSize, uploadBufferPointer, renderObjectBufferOffset);
                uploadBufferPointer += renderObjectBufferSize;
            }

            graphicsDevice->SubmitTransferCommands(sceneUploadBatch, uploadCommandBuffer);
            graphicsDevice->SubmitTransferBatch(sceneUploadBatch);
            graphicsDevice->WaitForTransferBatch(sceneUploadBatch);
        }
    }
} // namespace Bonsai
