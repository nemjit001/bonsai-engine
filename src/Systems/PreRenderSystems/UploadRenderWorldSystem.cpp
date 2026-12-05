#include "UploadRenderWorldSystem.hpp"

#include <cassert>
#include <Core/Logger.hpp>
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
        _sceneDataUploadBuffer.buffer.Reset();
    }

    void UploadRenderWorldSystem::Run([[maybe_unused]] double deltaTime, [[maybe_unused]] entt::registry& registry)
    {
        RenderWorld& renderWorld = _renderManager->GetRenderWorld();
        UploadSceneData(renderWorld);
    }

    void UploadRenderWorldSystem::UploadSceneData(RenderWorld& renderWorld)
    {
        // Get graphics device
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();

        // Get frames in flight and active frame
        uint32_t const framesInFlight = _renderManager->GetFramesInFlight();
        size_t const frameOffset = _renderManager->GetActiveFrameId() % framesInFlight;

        // Reallocate scene buffers & get worst-case upload buffer size
        size_t const requiredUploadBufferSize = renderWorld.GetUploadBufferSize();
        renderWorld.UpdateSceneBufferSizes(graphicsDevice, framesInFlight);
        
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

            _sceneDataUploadBuffer.buffer = graphicsDevice->CreateBuffer(uploadBufferDesc);
            _sceneDataUploadBuffer.size = nextUploadBufferSize;
            SPDLOG_TRACE("Reallocated upload buffer (required: {} bytes | allocated: {} bytes)", requiredUploadBufferSize, nextUploadBufferSize);
        }

        // Record scene data upload transfer batch
        TransferBatch* sceneUploadBatch = graphicsDevice->StartTransferBatch();
        GraphicsCommandBuffer* uploadCommandBuffer = graphicsDevice->BeginCommandBuffer();
        size_t uploadBufferPointer = 0;

        // Get buffer sizes
        size_t const cameraBufferSize = renderWorld.GetCameraBufferSize();
        if (cameraBufferSize > 0)
        {
            // Calculate buffer offset based on frame in flight index
            size_t const cameraBufferOffset = cameraBufferSize * frameOffset;

            graphicsDevice->CopyToBuffer(_sceneDataUploadBuffer.buffer.Get(), renderWorld.GetCameraData(), cameraBufferSize, uploadBufferPointer);
            uploadCommandBuffer->CopyBufferToBuffer(_sceneDataUploadBuffer.buffer.Get(), renderWorld.GetCameraBuffer().Get(), cameraBufferSize, uploadBufferPointer, cameraBufferOffset);
            uploadBufferPointer += cameraBufferSize;
        }

        size_t const renderObjectBufferSize = renderWorld.GetRenderObjectBufferSize();
        if (renderObjectBufferSize > 0)
        {
            // Calculate buffer offset based on frame in flight index
            size_t const renderObjectBufferOffset = renderObjectBufferSize * frameOffset;

            graphicsDevice->CopyToBuffer(_sceneDataUploadBuffer.buffer.Get(), renderWorld.GetRenderObjectData(), renderObjectBufferSize, uploadBufferPointer);
            uploadCommandBuffer->CopyBufferToBuffer(_sceneDataUploadBuffer.buffer.Get(), renderWorld.GetRenderObjectBuffer().Get(), renderObjectBufferSize, uploadBufferPointer, renderObjectBufferOffset);
            uploadBufferPointer += renderObjectBufferSize;
        }

        graphicsDevice->SubmitTransferCommands(sceneUploadBatch, uploadCommandBuffer);
        graphicsDevice->SubmitTransferBatch(sceneUploadBatch);
        graphicsDevice->WaitForTransferBatch(sceneUploadBatch);
    }
} // namespace Bonsai
