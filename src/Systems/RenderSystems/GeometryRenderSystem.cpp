#include "GeometryRenderSystem.hpp"

#include <cassert>
#include <Core/Logger.hpp>
#include "Renderer/RenderManager.hpp"
#include "Components/CameraComponent.hpp"
#include "Components/MeshComponent.hpp"
#include "Components/TransformComponent.hpp"

namespace Bonsai
{
    GeometryRenderSystem::GeometryRenderSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void GeometryRenderSystem::Run([[maybe_unused]] double deltaTime, entt::registry& registry)
    {
        // Get render world
        GeometryCache const& geometryCache = _renderManager->GetGeometryCache();
        RenderQueue& renderQueue = _renderManager->GetRenderQueue();

        // Get ECS views
        auto const& cameraView = registry.view<TransformComponent, CameraComponent>();
        auto const& renderObjectView = registry.view<TransformComponent, MeshComponent>();

        // Collect per-camera opaque geometry draw lists
        renderQueue.ClearRenderQueue(RenderQueueType::GeometryOpaque);
        for (auto const& [ cameraEntity, cameraTransformComponent, cameraComponent ] : cameraView.each())
        {
            CameraId const cameraId = cameraComponent.GetCameraId();
            for (auto const& [ renderObjectEntity, renderObjectTransformComponent, meshComponent ] : renderObjectView.each())
            {
                // Get render object data
                MeshId const meshId = meshComponent.GetMeshId();
                RenderObjectId const renderObjectId = meshComponent.GetRenderObjectId();

                // Record sub-mesh draw commands
                auto const mesh = meshComponent.GetMeshHandle().Get();
                auto const& subMeshes = mesh->GetSubmeshes();
                size_t const subMeshCount = subMeshes.size();
                for (size_t i = 0; i < subMeshCount; i++)
                {
                    // Get sub-mesh data
                    SubMeshId const subMeshId = static_cast<SubMeshId>(i);
                    MaterialId const materialId = meshComponent.GetMaterialId(subMeshId);

                    // Record draw command
                    GeometryDrawCommand drawCommand{};
                    drawCommand.sortKey.fields.cameraId = cameraId;
                    drawCommand.sortKey.fields.meshId = meshId;
                    drawCommand.sortKey.fields.materialId = materialId;
                    drawCommand.sortKey.fields.subMeshId = subMeshId;
                    drawCommand.sortKey.fields.renderObjectId = renderObjectId;

                    renderQueue.RecordGeometryDraw(RenderQueueType::GeometryOpaque, drawCommand);
                }
            }
        }

        // Sort render queue
        renderQueue.SortRenderQueue(RenderQueueType::GeometryOpaque);
    }
} // namespace Bonsai
