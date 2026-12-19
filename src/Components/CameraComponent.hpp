#pragma once
#ifndef BONSAI_CAMERA_COMPONENT_HPP
#define BONSAI_CAMERA_COMPONENT_HPP

#include <entt/entt.hpp>
#include "Camera/Camera.hpp"
#include "Rendering/RenderTypes.hpp"

namespace Bonsai
{
    /// @brief The CameraComponent attaches a virtual camera to an entity, to be used for rendering.
    /// It contains the camera parameters and related graphics resources.
    class CameraComponent
    {
    public:
        CameraComponent() = default;

        static void on_construct(entt::registry& registry, entt::entity const& entity);
        static void on_destroy(entt::registry& registry, entt::entity const& entity);

        Camera GetCamera() const { return _camera; }

        void SetCamera(Camera const& camera) { _camera = camera; }

        CameraId GetCameraId() const { return _cameraId; }

    private:
        Camera _camera = Camera();
        CameraId _cameraId = INVALID_RENDER_ID;
    };
} // namespace Bonsai

#endif //BONSAI_CAMERA_COMPONENT_HPP
