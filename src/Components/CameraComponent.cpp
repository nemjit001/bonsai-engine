#include "CameraComponent.hpp"

#include <Core/Logger.hpp>
#include "Scene/SceneManager.hpp"
#include "Services/ServiceLocator.hpp"

namespace Bonsai
{    
   void CameraComponent::on_construct([[maybe_unused]] entt::registry& registry, entt::entity const& entity)
   {
      CameraComponent& cameraComponent = registry.get<CameraComponent>(entity);

      // Register camera entity handle with render world
      SceneManager* sceneManager = ServiceLocator::GetSceneManager();
      auto& renderWorld = sceneManager->GetActiveScene().GetRenderWorld();
      cameraComponent._cameraId = renderWorld.AddCamera(entity);

      SPDLOG_TRACE("Constructed CameraComponent");
   }

   void CameraComponent::on_destroy([[maybe_unused]] entt::registry& registry, entt::entity const& entity)
   {
      // Remove camera entity handle from render world
      SceneManager* sceneManager = ServiceLocator::GetSceneManager();
      auto& renderWorld = sceneManager->GetActiveScene().GetRenderWorld();
      renderWorld.RemoveCamera(entity);

      SPDLOG_TRACE("Destroyed CameraComponent");
   }
} // namespace Bonsai
