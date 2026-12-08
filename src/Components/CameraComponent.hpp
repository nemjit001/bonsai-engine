#pragma once
#ifndef BONSAI_CAMERA_COMPONENT_HPP
#define BONSAI_CAMERA_COMPONENT_HPP

#include <entt/entt.hpp>
#include "Camera/Camera.hpp"
#include "Renderer/RenderWorld.hpp"

namespace Bonsai
{
    /// @brief The CameraComponent attaches a virtual camera to an entity, to be used for rendering.
    /// It contains the camera parameters and related graphics resources.
    class CameraComponent
    {
    public:
        CameraId GetCameraId() const { return _cameraId; }
        
        Camera& GetCamera() { return _camera; }
        Camera const& GetCamera() const { return _camera; }

        static void on_construct(entt::registry& registry, entt::entity const& entity);
        static void on_destroy(entt::registry& registry, entt::entity const& entity);

    private:
        CameraId _cameraId = INVALID_CAMERA_ID;
        Camera _camera = Camera();
    };
} // namespace Bonsai

#endif //BONSAI_CAMERA_COMPONENT_HPP
