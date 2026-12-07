#pragma once
#ifndef BONSAI_CAMERA_COMPONENT_HPP
#define BONSAI_CAMERA_COMPONENT_HPP

#include <entt/entt.hpp>
#include "Camera/Camera.hpp"

namespace Bonsai
{
    /// @brief The CameraComponent attaches a virtual camera to an entity, to be used for rendering.
    /// It contains the camera parameters and related graphics resources.
    struct CameraComponent
    {
        static void on_construct(entt::registry& registry, entt::entity const& entity);
        static void on_destroy(entt::registry& registry, entt::entity const& entity);

        Camera camera = Camera();
    };
} // namespace Bonsai

#endif //BONSAI_CAMERA_COMPONENT_HPP
