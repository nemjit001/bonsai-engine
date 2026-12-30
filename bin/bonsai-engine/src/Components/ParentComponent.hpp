#pragma once
#ifndef BONSAI_PARENT_COMPONENT_HPP
#define BONSAI_PARENT_COMPONENT_HPP

#include "Scene/Scene.hpp"

namespace Bonsai
{
    /// @brief The ParentComponent stores a parent for the current entity.
    struct ParentComponent
    {
        Entity parent = NullEntity;
    };
} // namespace Bonsai

#endif //BONSAI_PARENT_COMPONENT_HPP
