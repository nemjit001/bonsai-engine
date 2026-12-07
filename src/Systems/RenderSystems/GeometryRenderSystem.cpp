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
        RenderWorld const& renderWorld = _renderManager->GetRenderWorld();
        RenderQueue& renderQueue = _renderManager->GetRenderQueue();

        // Get ECS views
        auto const& cameraView = registry.view<TransformComponent, CameraComponent>();
        auto const& renderObjectView = registry.view<TransformComponent, MeshComponent>();

        // Collect per-camera opaque geometry draw lists
        renderQueue.ClearRenderQueue(RenderQueueType::GeometryOpaque);
        for (auto const& [ cameraEntity, cameraTransformComponent, cameraComponent ] : cameraView.each())
        {
            CameraId const cameraId = renderWorld.GetCameraId(cameraEntity);
            for (auto const& [ renderObjectEntity, renderObjectTransformComponent, meshComponent ] : renderObjectView.each())
            {
                // Verify mesh validity
                auto mesh = meshComponent.GetMeshHandle().Get();
                if (!mesh)
                {
                    SPDLOG_WARN("Invalid mesh encountered during draw call recording! (enitty: {})", entt::to_integral(renderObjectEntity));
                    continue;
                }

                // Get render object data
                RenderObjectId const renderObjectId = renderWorld.GetRenderObjectId(renderObjectEntity);
                MeshId const meshId = geometryCache.GetMeshId(meshComponent.GetMeshHandle());
                std::optional<RenderMesh> const renderMesh = geometryCache.GetRenderMesh(meshComponent.GetMeshHandle());
                if (!renderMesh.has_value())
                {
                    SPDLOG_WARN("Invalid render mesh encountered during draw call recording! (mesh: {})", meshComponent.GetMeshHandle().GetAssetId());
                    continue;
                }

                // Record sub-mesh draw commands
                for (size_t i = 0; i < mesh->GetSubmeshes().size(); i++)
                {
                    SubMeshId const subMeshId = static_cast<SubMeshId>(i);
                    std::optional<SubMeshDrawRange> const subMeshDrawRange = geometryCache.GetSubMeshDrawRange(meshComponent.GetMeshHandle(), subMeshId);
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
