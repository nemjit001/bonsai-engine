#include "CameraComponent.hpp"

#include <Core/Logger.hpp>
#include "Rendering/RenderManager.hpp"
#include "Services/ServiceLocator.hpp"

namespace Bonsai
{
    void CameraComponent::on_construct(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        CameraComponent& that = registry.get<CameraComponent>(entity);
        that._cameraId = renderManager->AddCamera(entity);

        SPDLOG_TRACE("Constructed CameraComponent for entity {}", entt::to_integral(entity));
    }

    void CameraComponent::on_destroy(entt::registry& registry, entt::entity const& entity)
    {
        RenderManager* renderManager = ServiceLocator::GetRenderManager();
        CameraComponent& that = registry.get<CameraComponent>(entity);
        renderManager->RemoveCamera(that._cameraId);

        SPDLOG_TRACE("Destroyed CameraComponent for entity {}", entt::to_integral(entity));
    }
} // namespace Bonsai
