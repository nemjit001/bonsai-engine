#pragma once
#ifndef BONSAI_TRANSFORM_COMPONENT_HPP
#define BONSAI_TRANSFORM_COMPONENT_HPP

#include <entt/entt.hpp>
#include <Math/Math.hpp>

namespace Bonsai
{
    /// @brief The TransformComponent contains a TRS transform for entities that places them in  the scene.
    /// An entity without a TransformComponent is assumed to have the identity transform.
    struct TransformComponent
    {
        /// @brief Get the local forward vector
        /// @return The local forward vector.
        glm::vec3 GetLocalForward() const;

        /// @brief Get the local right vector.
        /// @return The local right vector.
        glm::vec3 GetLocalRight() const;

        /// @brief Get the local up vector.
        /// @return The local up vector.
        glm::vec3 GetLocalUp() const;

        /// @brief Calculate the affine transformation matrix for this transform.
        /// @return The transformation matrix for this transform.
        glm::mat4 GetMatrix() const;

        glm::vec3 translation   = { 0.0F, 0.0F, 0.0F };
        glm::quat rotation      = { 1.0F, 0.0F, 0.0F, 0.0F };
        glm::vec3 scale         = { 1.0F, 1.0F, 1.0F };
    };

    inline glm::mat4 TransformComponent::GetMatrix() const
    {
        glm::mat4 const translated = glm::translate(glm::identity<glm::mat4>(), translation);
        glm::mat4 const rotated = translated * glm::mat4_cast(rotation);
        glm::mat4 const scaled = glm::scale(rotated, scale);
        return scaled;
    }
} // namespace Bonsai

#endif //BONSAI_TRANSFORM_COMPONENT_HPP
