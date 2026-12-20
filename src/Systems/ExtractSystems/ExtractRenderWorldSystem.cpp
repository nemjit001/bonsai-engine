#include "ExtractRenderWorldSystem.hpp"

#include <cassert>
#include "Rendering/RenderManager.hpp"
#include "Components/CameraComponent.hpp"
#include "Components/MaterialComponent.hpp"
#include "Components/MeshComponent.hpp"
#include "Components/TransformComponent.hpp"

namespace Bonsai
{
    ExtractRenderWorldSystem::ExtractRenderWorldSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "RenderManager is null!");
    }

    void ExtractRenderWorldSystem::Run([[maybe_unused]] double deltaTime, Scene& scene)
    {
        auto const& registry = scene.GetRegistry();
        auto const& cameras = registry.view<TransformComponent, CameraComponent>();
        auto const& renderObjects = registry.view<TransformComponent, MeshComponent, MaterialComponent>();

        // Sync cameras
        for (auto const& [ entity, transform, camera ] : cameras.each())
        {
            RenderCamera cameraData{};
            cameraData.view = glm::inverse(transform.GetMatrix());
            cameraData.project = camera.GetCamera().GetProjectionMatrix();

            _renderManager->SetCameraData(camera.GetCameraId(), cameraData);
        }

        // Sync render objects
        for (auto const& [ entity, transform, mesh, material ] : renderObjects.each())
        {
            RenderObject renderObjectData{};
            renderObjectData.transform = transform.GetMatrix();
            renderObjectData.meshId = mesh.GetMeshId();
            renderObjectData.materialId = material.GetMaterialId();

            _renderManager->SetRenderObjectData(mesh.GetRenderObjectId(), renderObjectData);
        }
    }
} // namespace Bonsai
