#pragma once
#ifndef BONSAI_TRANSFORM_COMPONENT_HPP
#define BONSAI_TRANSFORM_COMPONENT_HPP

#include "Scene/Transform.hpp"

namespace Bonsai
{
    /// @brief The TransformComponent stores the scene transform for an entity.
    struct TransformComponent
    {
        Transform transform; //< TRS scene transform
    };
} // namespace Bonsai

#endif //BONSAI_TRANSFORM_COMPONENT_HPP
