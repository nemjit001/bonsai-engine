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

        // Collect per-camera draw lists
        for (auto const& [ cameraEntity, cameraTransformComponent, cameraComponent ] : cameraView.each())
        {
            for (auto const& [ renderObjectEntity, renderObjectTransformComponent, meshComponent ] : renderObjectView.each())
            {
                //TODO(nemjit001): Record render object mesh draws
            }
        }

        //TODO(nemjit001): Sort draw commands by sort key
    }
} // namespace Bonsai
