#include "SyncRenderWorldSystem.hpp"

#include <cassert>
#include <Core/Logger.hpp>
#include "Renderer/RenderManager.hpp"
#include "Components/CameraComponent.hpp"
#include "Components/MeshComponent.hpp"
#include "Components/TransformComponent.hpp"

namespace Bonsai
{
    SyncRenderWorldSystem::SyncRenderWorldSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void SyncRenderWorldSystem::Run([[maybe_unused]] double deltaTime, Scene& scene)
    {
        entt::registry const& registry = scene.GetRegistry();
        RenderWorld& renderWorld = scene.GetRenderWorld();

        // Get relevant ECS views
        auto const& cameraView = registry.view<TransformComponent, CameraComponent>();
        auto const& renderObjectView = registry.view<TransformComponent, MeshComponent>();

        // Sync cameras
        for (auto const& [ entity, transformComponent, cameraComponent ] : cameraView.each())
        {
            // Check if camera entity already exists in the render world
            if (!renderWorld.HasCamera(entity))
            {
                SPDLOG_WARN("Found camera entity that does not exist in render world!");
                continue;
            }

            // Get camera matrices
            glm::mat4 const viewMatrix = glm::inverse(transformComponent.GetMatrix());
            glm::mat4 const projectionMatrix = cameraComponent.GetCamera().GetProjectionMatrix();

            // Write camera data to render world for entity
            Shader::Camera cameraData{};
            cameraData.viewProjectMatrix = projectionMatrix * viewMatrix;

            renderWorld.SetCameraData(cameraComponent.GetCameraId(), cameraData);
        }

        // Sync render objects
        for (auto const& [ entity, transformComponent, meshComponent ] : renderObjectView.each())
        {
            // Check if render object entity already exists in the render world
            if (!renderWorld.HasRenderObject(entity))
            {
                SPDLOG_WARN("Found render object entity that does not exist in render world!");
                continue;
            }

            // Write render transform to render world for entity
            Shader::RenderObject renderObjectData{};
            renderObjectData.modelMatrix = transformComponent.GetMatrix();
            renderObjectData.normalMatrix = glm::inverse(glm::transpose(glm::mat3(renderObjectData.modelMatrix)));

            renderWorld.SetRenderObjectData(meshComponent.GetRenderObjectId(), renderObjectData);
        }
    }
} // namespace Bonsai
