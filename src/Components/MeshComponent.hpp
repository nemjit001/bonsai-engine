#pragma once
#ifndef BONSAI_MESH_COMPONENT_HPP
#define BONSAI_MESH_COMPONENT_HPP

#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"

namespace Bonsai
{
    /// @brief The Mesh Component stores mesh data for an entity.
    class MeshComponent
    {
    public:
        AssetHandle<Mesh> meshHandle;
    };
} // namespace Bonsai

#endif //BONSAI_MESH_COMPONENT_HPP
