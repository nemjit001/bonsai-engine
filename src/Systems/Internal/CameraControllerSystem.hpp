#pragma once
#ifndef BONSAI_CAMERA_CONTROLLER_SYSTEM_HPP
#define BONSAI_CAMERA_CONTROLLER_SYSTEM_HPP

#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    struct TransformComponent;
    class InputManager;

    /// @brief The CameraControllerSystem is used to process input and control gameplay cameras.
    class CameraControllerSystem : public ECSSystem
    {
    public:
        CameraControllerSystem(InputManager* inputManager);

        void Run(double deltaTime, entt::registry& registry) override final;

    private:
        /// @brief Move a camera transform.
        /// @param deltaTime Time delta between updates.
        /// @param transformComponent Transform to move.
        void Move(double deltaTime, TransformComponent& transformComponent);

        /// @brief Apply look rotation to a camera transform.
        /// @param transformComponent Transform to rotate.
        void Look(TransformComponent& transformComponent);

    private:
        InputManager* _inputManager = nullptr;
        float _movementSpeed = 10.0F;   //< In units / second
        float _rotationSpeed = 0.5F;    //< In degrees / second
        float _cameraYaw = 0.0F;
        float _cameraPitch = 0.0F;
    };
} // namespace Bonsai

#endif //BONSAI_CAMERA_CONTROLLER_SYSTEM_HPP
