#pragma once
#ifndef BONSAI_MATERIAL_COMPONENT_HPP
#define BONSAI_MATERIAL_COMPONENT_HPP

#include "Assets/AssetManager.hpp"
#include "Assets/Material.hpp"

namespace Bonsai
{
    /// @brief The MaterialComponent stores an asset handle to a material.
    struct MaterialComponent
    {
        AssetHandle<Material> material;
    };
} // namespace Bonsai

#endif //BONSAI_MATERIAL_COMPONENT_HPP
