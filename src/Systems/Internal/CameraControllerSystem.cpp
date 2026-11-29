#include "CameraControllerSystem.hpp"

#include <cassert>
#include "Input/InputManager.hpp"
#include "Components/CameraComponent.hpp"
#include "Components/TransformComponent.hpp"

namespace Bonsai
{
    CameraControllerSystem::CameraControllerSystem(InputManager* inputManager)
        :
        _inputManager(inputManager)
    {
        assert(_inputManager != nullptr && "inputManager was null!");
    }

    void CameraControllerSystem::Run(double deltaTime, entt::registry& registry)
    {
        // Get the camera view
        auto const& cameraView = registry.view<TransformComponent, CameraComponent>();

        // Get components for first camera
        entt::entity const firstCamera = cameraView.front();
        auto& transformComponent = registry.get<TransformComponent>(firstCamera);
        auto& cameraComponent = registry.get<CameraComponent>(firstCamera);

        // Get camera vectors
        glm::vec3 const forward = transformComponent.GetLocalForward();
        glm::vec3 const right = transformComponent.GetLocalRight();

        // Apply movement input
        glm::vec3 moveDirection = { 0.0F, 0.0F, 0.0F };
        if (_inputManager->IsKeyPressed(PhysicalKeyCode_W)) {
            moveDirection += forward;
        }
        if (_inputManager->IsKeyPressed(PhysicalKeyCode_S)) {
            moveDirection -= forward;
        }
        if (_inputManager->IsKeyPressed(PhysicalKeyCode_D)) {
            moveDirection += right;
        }
        if (_inputManager->IsKeyPressed(PhysicalKeyCode_A)) {
            moveDirection -= right;
        }

        // Clamp move direction
        moveDirection = glm::clamp(moveDirection, -1.0F, 1.0F);

        // Apply movement input
        transformComponent.translation += moveDirection * _movementSpeed * static_cast<float>(deltaTime);
    }
} // namespace Bonsai
