#pragma once
#ifndef BONSAI_CAMERA_CONTROLLER_SYSTEM_HPP
#define BONSAI_CAMERA_CONTROLLER_SYSTEM_HPP

#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    class InputManager;

    /// @brief The CameraControllerSystem is used to process input and control gameplay cameras.
    class CameraControllerSystem : public ECSSystem
    {
    public:
        CameraControllerSystem(InputManager* inputManager);

        void Run(double deltaTime, entt::registry& registry) override final;

    private:
        InputManager* _inputManager = nullptr;
        float _movementSpeed = 10.0F;   // In units / second
    };
} // namespace Bonsai

#endif //BONSAI_CAMERA_CONTROLLER_SYSTEM_HPP
