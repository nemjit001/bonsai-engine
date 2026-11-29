#include "GeometryRenderSystem.hpp"

#include <cassert>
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
        RenderWorld& renderWorld = _renderManager->GetRenderWorld();

        // Get ECS views
        auto const& cameraView = registry.view<TransformComponent, CameraComponent>();
        auto const& renderObjectView = registry.view<TransformComponent, MeshComponent>();

        // Clear render queues
        renderWorld.geometryRenderQueue.clear();

        // Collect per-camera draw lists
        for (auto const& [ cameraEntity, cameraTransformComponent, cameraComponent ] : cameraView.each())
        {
            // Get camera id
            CameraId const cameraId = renderWorld.entityToCamera.at(cameraEntity);

            for (auto const& [ renderObjectEntity, renderObjectTransformComponent, meshComponent ] : renderObjectView.each())
            {
                // Get render object and mesh ids
                RenderObjectId const renderObjectId = renderWorld.entityToRenderObject.at(renderObjectEntity);
                MeshId const meshId = renderWorld.geometryCache.at(meshComponent.meshHandle);

                // Get mesh data
                auto const mesh = meshComponent.meshHandle.Get();
                auto const& subMeshes = mesh->GetSubmeshes();

                // Record geometry draw commands
                RenderMesh const& renderMesh = renderWorld.renderMeshes[meshId];
                for (uint32_t subMeshId = 0; subMeshId < renderMesh.subMeshCount; subMeshId++)
                {
                    GeometryDrawCommand drawCommand{};
                    drawCommand.sortKey.fields.cameraId = cameraId;
                    drawCommand.sortKey.fields.meshId = meshId;
                    drawCommand.sortKey.fields.subMeshId = subMeshId;
                    drawCommand.sortKey.fields.objectId = renderObjectId;
                    drawCommand.renderMesh = renderMesh;
                    drawCommand.subMesh = subMeshes[subMeshId];

                    renderWorld.geometryRenderQueue.push_back(drawCommand);
                }
            }
        }

        // Sort draw commands by sort key
        std::sort(
            renderWorld.geometryRenderQueue.begin(),
            renderWorld.geometryRenderQueue.end(),
            [](GeometryDrawCommand const& a, GeometryDrawCommand const& b) {
                return a.sortKey.value < b.sortKey.value;
            }
        );
    }
} // namespace Bonsai
