#include "CameraComponent.hpp"

#include <Core/Logger.hpp>
#include "Renderer/RenderManager.hpp"
#include "Services/ServiceLocator.hpp"

namespace Bonsai
{    
   void CameraComponent::on_construct([[maybe_unused]] entt::registry& registry, entt::entity const& entity)
   {
      // Register camera entity handle with render world
      RenderManager* renderManager = ServiceLocator::GetRenderManager();
      auto& renderWorld = renderManager->GetRenderWorld();
      renderWorld.AddCamera(entity);
      SPDLOG_TRACE("Constructed CameraComponent");
   }

   void CameraComponent::on_destroy([[maybe_unused]] entt::registry& registry, entt::entity const& entity)
   {
      // Remove camera entity handle from render world
      RenderManager* renderManager = ServiceLocator::GetRenderManager();
      auto& renderWorld = renderManager->GetRenderWorld();
      renderWorld.RemoveCamera(entity);
      SPDLOG_TRACE("Destroyed CameraComponent");
   }
} // namespace Bonsai
