#include "UploadTextureSystem.hpp"

#include "Renderer/RenderManager.hpp"

namespace Bonsai
{
    UploadTextureSystem::UploadTextureSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void UploadTextureSystem::Run([[maybe_unused]] double deltaTime, [[maybe_unused]] entt::registry& registry)
    {
        // Get graphics device, texture cache, and upload pool
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();
        TextureCache& textureCache = _renderManager->GetTextureCache();
        UploadPool& uploadPool = _renderManager->GetUploadPool();

        // Record texture data upload transfer batch
        TransferBatch* sceneUploadBatch = graphicsDevice->StartTransferBatch();
        GraphicsCommandBuffer* uploadCommandBuffer = graphicsDevice->BeginCommandBuffer();
        textureCache.UploadTextureData(uploadPool, uploadCommandBuffer);

        graphicsDevice->SubmitTransferCommands(sceneUploadBatch, uploadCommandBuffer);
        graphicsDevice->SubmitTransferBatch(sceneUploadBatch);
        graphicsDevice->WaitForTransferBatch(sceneUploadBatch);
    }
} // namespace Bonsai