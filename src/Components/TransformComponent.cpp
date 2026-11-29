#include "TransformComponent.hpp"

namespace Bonsai
{
    glm::vec3 TransformComponent::GetLocalForward() const
    {
        return rotation * Math::WorldForward;
    }

    glm::vec3 TransformComponent::GetLocalRight() const
    {
        return rotation * Math::WorldRight;
    }

    glm::vec3 TransformComponent::GetLocalUp() const
    {
        return rotation * Math::WorldUp;
    }
} // namespace Bonsai
