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

    void SyncRenderWorldSystem::Run([[maybe_unused]] double deltaTime, entt::registry& registry)
    {
        // Get the render world
        RenderWorld& renderWorld = _renderManager->GetRenderWorld();

        // Get relevant ECS views
        auto const& cameraView = registry.view<TransformComponent, CameraComponent>();
        auto const& renderObjectView = registry.view<TransformComponent, MeshComponent>();

        // Sync cameras
        for (auto const& [ entity, transformComponent, cameraComponent ] : cameraView.each())
        {
            // Check if camera entity already exists in the render world
            if (!renderWorld.HasCamera(entity))
            {
                // Create camera entity in render world
                CameraId const cameraId = renderWorld.AddCamera(entity);
                SPDLOG_TRACE("Added camera to render world (entity: {} | camera id: {})", entt::to_integral(entity), cameraId);
            }

            // Get camera matrices
            glm::mat4 const viewMatrix = glm::inverse(transformComponent.GetMatrix());
            glm::mat4 const projectionMatrix = cameraComponent.camera.GetProjectionMatrix();

            // Write camera data to render world for entity
            Shader::Camera cameraData{};
            cameraData.viewProjectMatrix = projectionMatrix * viewMatrix;

            renderWorld.SetCameraData(entity, cameraData);
        }

        // Sync render objects
        for (auto const& [ entity, transformComponent, meshComponent ] : renderObjectView.each())
        {
            // Check if render object entity already exists in the render world
            if (!renderWorld.HasRenderObject(entity))
            {
                // Create render object entity in render world
                RenderObjectId const renderObjectId = renderWorld.AddRenderObject(entity);
                SPDLOG_TRACE("Added render object to render world (entity: {} | render object id: {})", entt::to_integral(entity), renderObjectId);
            }

            // Write render transform to render world for entity
            Shader::RenderObject renderObjectData{};
            renderObjectData.modelMatrix = transformComponent.GetMatrix();
            renderObjectData.normalMatrix = glm::inverse(glm::transpose(glm::mat3(renderObjectData.modelMatrix)));

            renderWorld.SetRenderObjectData(entity, renderObjectData);
        }
    }
} // namespace Bonsai
