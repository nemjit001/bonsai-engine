#pragma once
#ifndef BONSAI_CAMERA_HPP
#define BONSAI_CAMERA_HPP

#include <cstdint>
#include <Math/Math.hpp>

namespace Bonsai
{
    /// @brief Enumeration of available camera types.
    enum class CameraType : uint8_t
    {
        Perspective     = 0,
        Orthographic    = 1,
    };

    /// @brief Perspective camera parameters.
    struct PerspectiveCamera
    {
        float aspectRatio   = 1.0F;     //< frustum aspect ratio
        float yFov          = 60.0F;    //< vertical field of view in degrees
        float zNear         = 0.05F;    //< near plane
        float zFar          = 1000.0F;  //< far plane
    };

    /// @brief Orthographic camera parameters.
    struct OrthographicCamera
    {
        float aspectRatio   = 1.0F;     //< frustum aspect ratio
        float yMag          = 100.0F;   //< vertical frustum magnitude
        float zNear         = 0.05F;    //< near plane
        float zFar          = 1000.0F;  //< far plane
    };

    /// @brief The Camera contains camera parameters.
    class Camera
    {
    public:
        Camera() = default;
        explicit Camera(PerspectiveCamera const& parameters) noexcept;
        explicit Camera(OrthographicCamera const& parameters) noexcept;

        /// @brief Get the camera projection matrix.
        /// @return The camera projection matrix.
        glm::mat4 GetMatrix();

        /// @brief Get the perspective parameters for the camera.
        /// @return The perspective parameters.
        PerspectiveCamera GetPerspectiveCameraParameters() const;

        /// @brief Set the perspective parameters for the camera.
        /// @param parameters The new parameters.
        void SetPerspectiveCameraParameters(PerspectiveCamera const& parameters);

        /// @brief Get the orthographic parameters for the camera.
        /// @return The orthographic parameters.
        OrthographicCamera GetOrthographicCameraParameters() const;

        /// @brief Set the orthographic parameters for the camera.
        /// @param parameters The new parameters.
        void SetOrthographicCameraParameters(OrthographicCamera const& parameters);

    private:
        /// @brief Recalculate the projection matrix for the camera.
        /// @return The projection matrix.
        glm::mat4 RecalculateMatrix() const;

        /// @brief Recalculate the perspective projection matrix for the camera.
        /// @return The projection matrix.
        glm::mat4 RecalculatePerspectiveMatrix(PerspectiveCamera const parameters) const;

        /// @brief Recalculate the orthographic projection matrix for the camera.
        /// @return The projection matrix.
        glm::mat4 RecalculateOrthographicMatrix(OrthographicCamera const& parameters) const;

    private:
        bool _isDirty = true;
        glm::mat4 _matrix = glm::identity<glm::mat4>();
        CameraType _cameraType = CameraType::Perspective;
        PerspectiveCamera _perspective = {};
        OrthographicCamera _orthographic = {};
    };
} // namespace Bonsai

#endif //BONSAI_CAMERA_HPP
