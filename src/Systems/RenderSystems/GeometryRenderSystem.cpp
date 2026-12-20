#include "GeometryRenderSystem.hpp"

#include <cassert>
#include "Rendering/RenderManager.hpp"
#include "Components/CameraComponent.hpp"
#include "Components/MaterialComponent.hpp"
#include "Components/MeshComponent.hpp"
#include "Components/TransformComponent.hpp"

namespace Bonsai
{
    GeometryRenderSystem::GeometryRenderSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "RenderManager is null!");
    }

    void GeometryRenderSystem::Run([[maybe_unused]] double deltaTime, Scene& scene)
    {
        auto const& registry = scene.GetRegistry();
        auto const& cameras = registry.view<TransformComponent, CameraComponent>();
        auto const& renderObjects = registry.view<TransformComponent, MeshComponent, MaterialComponent>();

        for (auto const& [ cameraEntity, cameraTransform, camera ] : cameras.each())
        {
            // TODO(nemjit001): Record draw into correct render queues (based on mesh/material settings)
            for (auto const& [ renderEntity, renderTransform, mesh, material ] : renderObjects.each())
            {
                _renderManager->AddGeometryDraw(RenderPassType::OpaqueGeometry,
                    camera.GetCameraId(),
                    mesh.GetRenderObjectId(),
                    mesh.GetMeshId(),
                    material.GetMaterialId()
                );
            }
        }
    }
} // namespace Bonsai
