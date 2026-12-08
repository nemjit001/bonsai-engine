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
                // Verify mesh validity
                auto mesh = meshComponent.GetMeshHandle().Get();
                if (!mesh)
                {
                    SPDLOG_WARN("Invalid mesh encountered during draw call recording! (entity: {})", entt::to_integral(renderObjectEntity));
                    continue;
                }

                // Get render object data
                MeshId const meshId = meshComponent.GetMeshId();
                RenderObjectId const renderObjectId = meshComponent.GetRenderObjectId();
                std::optional<RenderMesh> const renderMesh = geometryCache.GetRenderMesh(meshId);
                if (!renderMesh.has_value())
                {
                    SPDLOG_WARN("Invalid render mesh encountered during draw call recording! (mesh: {})", meshComponent.GetMeshHandle().GetAssetId());
                    continue;
                }

                // Record sub-mesh draw commands
                auto const& subMeshes = mesh->GetSubmeshes();
                for (size_t i = 0; i < subMeshes.size(); i++)
                {
                    SubMeshId const subMeshId = static_cast<SubMeshId>(i);
                    std::optional<SubMeshDrawRange> const subMeshDrawRange = geometryCache.GetSubMeshDrawRange(meshComponent.GetMeshId(), subMeshId);
                    if (!subMeshDrawRange.has_value())
                    {
                        SPDLOG_WARN("Invalid sub mesh encountered during draw call recording! (meshId: {}, subMeshId: {})", meshId, subMeshId);
                        break;
                    }

                    // Record draw command
                    GeometryDrawCommand drawCommand{};
                    drawCommand.sortKey.fields.cameraId = cameraId;
                    drawCommand.sortKey.fields.meshId = meshId;
                    drawCommand.sortKey.fields.subMeshId = subMeshId;
                    drawCommand.sortKey.fields.renderObjectId = renderObjectId;
                    drawCommand.renderMesh = renderMesh.value();
                    drawCommand.subMeshDrawRange = subMeshDrawRange.value();

                    renderQueue.RecordGeometryDraw(RenderQueueType::GeometryOpaque, drawCommand);
                }
            }
        }

        // Sort render queue
        renderQueue.SortRenderQueue(RenderQueueType::GeometryOpaque);
    }
} // namespace Bonsai
