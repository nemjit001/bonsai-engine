#pragma once
#ifndef BONSAI_MESH_COMPONENT
#define BONSAI_MESH_COMPONENT

#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"

namespace Bonsai
{
    /// @brief The MeshComponent stores an asset handle to a mesh.
    struct MeshComponent
    {
        AssetHandle<Mesh> mesh;
    };
} // namespace Bonsai

#endif //BONSAI_MESH_COMPONENT
