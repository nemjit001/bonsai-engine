#include "UploadGeometrySystem.hpp"

#include <cassert>
#include "Renderer/RenderManager.hpp"

namespace Bonsai
{
    UploadGeometrySystem::UploadGeometrySystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void UploadGeometrySystem::Run([[maybe_unused]] double deltaTime, [[maybe_unused]] entt::registry& registry)
    {
        // Get graphics device, geometry cache, and upload pool
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();
        GeometryCache& geometryCache = _renderManager->GetGeometryCache();
        UploadPool& uploadPool = _renderManager->GetUploadPool();

        // Update mesh buffer sizes
        geometryCache.UpdateMeshBufferSizes(graphicsDevice);

        // Record geometry data upload transfer batch
        TransferBatch* sceneUploadBatch = graphicsDevice->StartTransferBatch();
        GraphicsCommandBuffer* uploadCommandBuffer = graphicsDevice->BeginCommandBuffer();
        geometryCache.UploadMeshData(uploadPool, uploadCommandBuffer);

        graphicsDevice->SubmitTransferCommands(sceneUploadBatch, uploadCommandBuffer);
        graphicsDevice->SubmitTransferBatch(sceneUploadBatch);
        graphicsDevice->WaitForTransferBatch(sceneUploadBatch);
    }
} // namespace Bonsai
