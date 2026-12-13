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
                std::optional<RenderMesh> const renderMesh = geometryCache.GetRenderMesh(meshId);
                if (!renderMesh.has_value())
                {
                    SPDLOG_WARN("Invalid render mesh encountered during draw call recording! (mesh: {})", meshComponent.GetMeshHandle().GetAssetId());
                    continue;
                }

                // Record sub-mesh draw commands
                auto const mesh = meshComponent.GetMeshHandle().Get();
                auto const& subMeshes = mesh->GetSubmeshes();
                size_t const subMeshCount = subMeshes.size();
                for (size_t i = 0; i < subMeshCount; i++)
                {
                    // Get sub-mesh data
                    SubMesh const& subMesh = subMeshes[i];
                    SubMeshId const subMeshId = static_cast<SubMeshId>(i);
                    MaterialId const materialId = meshComponent.GetMaterialId(subMeshId);

                    // Get sub-mesh draw range
                    std::optional<SubMeshDrawRange> const subMeshDrawRange = geometryCache.GetSubMeshDrawRange(meshId, subMeshId);
                    if (!subMeshDrawRange.has_value())
                    {
                        SPDLOG_WARN("Invalid sub mesh encountered during draw call recording! (meshId: {}, subMeshId: {})", meshId, subMeshId);
                        break;
                    }

                    // Record draw command
                    GeometryDrawCommand drawCommand{};
                    drawCommand.sortKey.fields.cameraId = cameraId;
                    drawCommand.sortKey.fields.meshId = meshId;
                    drawCommand.sortKey.fields.materialId = materialId;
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
