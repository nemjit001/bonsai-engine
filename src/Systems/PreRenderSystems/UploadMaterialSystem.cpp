#include "UploadMaterialSystem.hpp"

#include  <cassert>
#include "Renderer/RenderManager.hpp"

namespace Bonsai
{
    UploadMaterialSystem::UploadMaterialSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void UploadMaterialSystem::Run([[maybe_unused]] double deltaTime, [[maybe_unused]] entt::registry& registry)
    {
        // Get graphics device, material cache, and upload pool
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();
        MaterialCache& materialCache = _renderManager->GetMaterialCache();
        UploadPool& uploadPool = _renderManager->GetUploadPool();

        // Record material data upload transfer batch
        TransferBatch* sceneUploadBatch = graphicsDevice->StartTransferBatch();
        GraphicsCommandBuffer* uploadCommandBuffer = graphicsDevice->BeginCommandBuffer();
        materialCache.UploadMaterialData(uploadPool, uploadCommandBuffer);

        graphicsDevice->SubmitTransferCommands(sceneUploadBatch, uploadCommandBuffer);
        graphicsDevice->SubmitTransferBatch(sceneUploadBatch);
        graphicsDevice->WaitForTransferBatch(sceneUploadBatch);
    }
} // namespace Bonsai
