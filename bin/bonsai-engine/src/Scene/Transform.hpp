#pragma once
#ifndef BONSAI_TRANSFORM_HPP
#define BONSAI_TRANSFORM_HPP

#include <Math/Math.hpp>

namespace Bonsai
{
    /// @brief The Transform contains a TRS scene transform.
    class Transform
    {
    public:
        /// @brief Get the local forward vector.
        /// @return The local forward.
        glm::vec3 GetLocalForward() const;

        /// @brief Get the local right vector.
        /// @return The local right.
        glm::vec3 GetLocalRight() const;

        /// @brief Get the local up vector.
        /// @return The local up.
        glm::vec3 GetLocalUp() const;

        /// @brief Get the local affine transformation matrix for the transform.
        /// @return The transformation matrix.
        glm::mat4 GetMatrix();

        /// @brief Set the transform translation.
        /// @param translation The new translation.
        void SetTranslation(glm::vec3 const& translation) { _isDirty = true; _translation = translation; }

        /// @brief Get the transform translation.
        /// @return The translation.
        glm::vec3 GetTranslation() const { return _translation; }

        /// @brief Set the transform rotation.
        /// @param rotation The new rotation.
        void SetRotation(glm::quat const& rotation) { _isDirty = true; _rotation = rotation; }

        /// @brief Get the transform rotation.
        /// @return The rotation.
        glm::quat GetRotation() const { return _rotation; }

        /// @brief Set the transform scale.
        /// @param scale The new scale.
        void SetScale(glm::vec3 const& scale) { _isDirty = true; _scale = scale; }

        /// @brief Get the transform scale.
        /// @return The scale.
        glm::vec3 GetScale() const { return _scale; }

    private:
        /// @brief Recalculate the local affine transformation matrix for the transform.
        /// @return The calculated transformation matrix.
        glm::mat4 RecalculateMatrix() const;

    private:
        bool _isDirty = true;
        glm::mat4 _local = glm::identity<glm::mat4>();
        glm::vec3 _translation = { 0.0F, 0.0F, 0.0F };
        glm::quat _rotation = { 1.0F, 0.0F, 0.0F, 0.0F };
        glm::vec3 _scale = { 1.0F, 1.0F, 1.0F };
    };
} // namespace Bonsai

#endif //BONSAI_TRANSFORM_HPP
