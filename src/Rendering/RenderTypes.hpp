#pragma once
#ifndef BONSAI_RENDER_TYPES_HPP
#define BONSAI_RENDER_TYPES_HPP

#include <cstdint>

namespace Bonsai
{
    using SamplerId         = uint32_t;
    using TextureId         = uint32_t;
    using MaterialId        = uint32_t;
    using MeshId            = uint32_t;
    using SubMeshId         = uint32_t;
    using CameraId          = uint32_t;
    using RenderObjectId    = uint32_t;
    
    /// @brief Invalid sampler id, used to mark invalid samplers.
    static constexpr TextureId      INVALID_SAMPLER_ID          = ~0;
    /// @brief Invalid texture id, used to mark invalid textures.
    static constexpr TextureId      INVALID_TEXTURE_ID          = ~0;
    /// @brief Invalid mesh id, used to mark invalid meshes.
    static constexpr MeshId         INVALID_MESH_ID             = ~0;
    /// @brief Invalid sub-mesh id, used to mark invalid sub-meshes.
    static constexpr SubMeshId      INVALID_SUB_MESH_ID         = ~0;
    /// @brief Invalid material id, used to mark invalid materials.
    static constexpr MaterialId     INVALID_MATERIAL_ID         = ~0;
    /// @brief Invalid camera id, used to mark invalid cameras.
    static constexpr CameraId       INVALID_CAMERA_ID           = ~0;
    /// @brief Invalid render object id, used to mark invalid render objects
    static constexpr RenderObjectId INVALID_RENDER_OBJECT_ID    = ~0;
} // namespace Bonsai

#endif //BONSAI_RENDER_TYPES_HPP
