#pragma once
#ifndef BONSAI_CAMERA_COMPONENT_HPP
#define BONSAI_CAMERA_COMPONENT_HPP

#include "Scene/Camera.hpp"
#include "Scene/Scene.hpp"

namespace Bonsai
{
    /// @brief The ActiveCameraTag is used to mark camera entities as being active.
    BONSAI_COMPONENT_TAG(ActiveCameraTag);

    /// @brief The CameraComponent stores camera and view data for an entity.
    struct CameraComponent
    {
        Camera camera; //< Camera parameters
    };
} // namespace Bonsai

#endif //BONSAI_CAMERA_COMPONENT_HPP
