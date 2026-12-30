#include "Camera.hpp"

#include <Core/Logger.hpp>

namespace Bonsai
{
    Camera::Camera(PerspectiveCamera const& parameters) noexcept
        :
        _cameraType(CameraType::Perspective),
        _perspective(parameters)
    {
        //
    }

    Camera::Camera(OrthographicCamera const& parameters) noexcept
        :
        _cameraType(CameraType::Orthographic),
        _orthographic(parameters)
    {
        //
    }

    glm::mat4 Camera::GetMatrix()
    {
        if (_isDirty)
        {
            _matrix = RecalculateMatrix();
            _isDirty = false;
        }
        return _matrix;
    }

    PerspectiveCamera Camera::GetPerspectiveCameraParameters() const
    {
        return _perspective;
    }

    void Camera::SetPerspectiveCameraParameters(PerspectiveCamera const& parameters)
    {
        _isDirty = true;
        _cameraType = CameraType::Perspective;
        _perspective = parameters;
    }

    OrthographicCamera Camera::GetOrthographicCameraParameters() const
    {
        return _orthographic;
    }

    void Camera::SetOrthographicCameraParameters(OrthographicCamera const& parameters)
    {
        _isDirty = true;
        _cameraType = CameraType::Orthographic;
        _orthographic = parameters;
    }

    glm::mat4 Camera::RecalculateMatrix() const
    {
        switch (_cameraType)
        {
        case CameraType::Perspective:
            return RecalculatePerspectiveMatrix(_perspective);
        case CameraType::Orthographic:
            return RecalculateOrthographicMatrix(_orthographic);
        default:
            break;
        }

        BONSAI_LOG_WARN("Invalid camera type encountered, returning identity!");
        return glm::identity<glm::mat4>();
    }

    glm::mat4 Camera::RecalculatePerspectiveMatrix(PerspectiveCamera const parameters) const
    {
        return glm::perspective(glm::radians(parameters.yFov), parameters.aspectRatio, parameters.zNear, parameters.zFar);
    }

    glm::mat4 Camera::RecalculateOrthographicMatrix(OrthographicCamera const& parameters) const
    {
        // Calculate the orthographic projection around the center point defined by xMag and yMag
        float const xMag = parameters.yMag * parameters.aspectRatio;
        return glm::ortho(
            -0.5F * xMag,
            0.5F * xMag,
            -0.5F * parameters.yMag,
            0.5F * parameters.yMag,
            parameters.zNear, parameters.zNear
        );
    }
} // namespace Bonsai
