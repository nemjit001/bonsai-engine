#include "Transform.hpp"

namespace Bonsai
{
    glm::vec3 Transform::GetLocalForward() const
    {
        return _rotation * Math::WorldForward;
    }

    glm::vec3 Transform::GetLocalRight() const
    {
        return _rotation * Math::WorldRight;
    }

    glm::vec3 Transform::GetLocalUp() const
    {
        return _rotation * Math::WorldUp;
    }

    glm::mat4 Transform::GetMatrix()
    {
        if (_isDirty)
        {
            _local = RecalculateMatrix();
            _isDirty = false;
        }
        return _local;   
    }

    glm::mat4 Transform::RecalculateMatrix() const
    {
        glm::mat4 const translated = glm::translate(glm::identity<glm::mat4>(), _translation);
        glm::mat4 const rotated = translated * glm::mat4_cast(_rotation);
        glm::mat4 const scaled = glm::scale(rotated, _scale);
        return scaled;
    }
} // namespace Bonsai
