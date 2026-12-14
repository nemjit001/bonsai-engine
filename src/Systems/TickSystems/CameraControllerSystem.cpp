#include "CameraControllerSystem.hpp"

#include <cassert>
#include <Core/Logger.hpp>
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

    void CameraControllerSystem::Run(double deltaTime, Scene& scene)
    {
        // Get the camera view
        entt::registry& registry = scene.GetRegistry();
        auto const& cameraView = registry.view<TransformComponent, CameraComponent>();

        // Get components for first camera
        entt::entity const firstCamera = cameraView.front();
        if (firstCamera == entt::null)
        {
            SPDLOG_WARN("No camera entity in the scene!");
            return;
        }

        auto& transformComponent = registry.get<TransformComponent>(firstCamera);
        if (_inputManager->IsButtonPressed(MouseButton_Right))
        {
            Move(deltaTime, transformComponent);
            Look(transformComponent);
        }
    }

    void CameraControllerSystem::Move(double deltaTime, TransformComponent& transformComponent)
    {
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
        if (_inputManager->IsKeyPressed(PhysicalKeyCode_E)) {
            moveDirection += Math::WorldUp;
        }
        if (_inputManager->IsKeyPressed(PhysicalKeyCode_Q)) {
            moveDirection -= Math::WorldUp;
        }

        // Clamp move direction
        moveDirection = glm::clamp(moveDirection, -1.0F, 1.0F);

        // Apply movement input
        transformComponent.translation += moveDirection * _movementSpeed * static_cast<float>(deltaTime);
    }

    void CameraControllerSystem::Look(TransformComponent& transformComponent)
    {
        // Get mouse delta
        float xDelta = 0.0F, yDelta = 0.0F;
        _inputManager->GetMouseDelta(xDelta, yDelta);

        // Calculate rotation angles
        float const yawAngle = xDelta * _rotationSpeed;
        float const pitchAngle = yDelta * _rotationSpeed;

        // Calculate camera yaw and pitch
        _cameraYaw += yawAngle;
        _cameraPitch += pitchAngle;
        _cameraPitch = std::clamp(_cameraPitch, -90.0F, 90.0F); // Ensure pitch is clamped between [-85, 85] degrees

        // Apply pitch and yaw rotation
        glm::quat const yawRotation = glm::rotate(glm::identity<glm::quat>(), glm::radians(_cameraYaw), Math::WorldUp);
        glm::quat const pitchRotation = glm::rotate(glm::identity<glm::quat>(), glm::radians(_cameraPitch), yawRotation * Math::WorldRight);
        
        // Set new camera rotation
        transformComponent.rotation = pitchRotation * yawRotation;
    }
} // namespace Bonsai
