#include "UploadRenderWorldSystem.hpp"

#include <cassert>
#include <Core/Logger.hpp>
#include "Renderer/RenderManager.hpp"

namespace Bonsai
{
    UploadRenderWorldSystem::UploadRenderWorldSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void UploadRenderWorldSystem::Run([[maybe_unused]] double deltaTime, [[maybe_unused]] entt::registry& registry)
    {
        // Get graphics device, render world, and upload pool
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();
        RenderWorld& renderWorld = _renderManager->GetRenderWorld();
        UploadPool& uploadPool = _renderManager->GetUploadPool();

        // Get frames in flight and active frame
        uint32_t const framesInFlight = _renderManager->GetFramesInFlight();
        size_t const frameOffset = _renderManager->GetActiveFrameId() % framesInFlight;

        // Update scene buffer sizes
        renderWorld.UpdateSceneBufferSizes(graphicsDevice, framesInFlight);

        // Record scene data upload transfer batch
        TransferBatch* sceneUploadBatch = graphicsDevice->StartTransferBatch();
        GraphicsCommandBuffer* uploadCommandBuffer = graphicsDevice->BeginCommandBuffer();
        renderWorld.UploadSceneData(uploadPool, uploadCommandBuffer, frameOffset);

        graphicsDevice->SubmitTransferCommands(sceneUploadBatch, uploadCommandBuffer);
        graphicsDevice->SubmitTransferBatch(sceneUploadBatch);
        graphicsDevice->WaitForTransferBatch(sceneUploadBatch);
    }
} // namespace Bonsai
