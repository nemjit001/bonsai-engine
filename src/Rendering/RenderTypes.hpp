#pragma once
#ifndef BONSAI_RENDER_TYPES_HPP
#define BONSAI_RENDER_TYPES_HPP

#include <cstdint>
#include <Math/Math.hpp>

namespace Bonsai
{
    using CameraId = uint32_t;
    using MeshId = uint32_t;
    using MaterialId = uint32_t;
    using RenderObjectId = uint32_t;
    using TextureId = uint32_t;

    /// @brief Invalid render id, returned when render id assignment fails.
    static constexpr uint32_t INVALID_RENDER_ID = (~0u);

    /// @brief The RenderMaterial contains material data for rendering.
    struct RenderMaterial
    {
        glm::vec3 albedo;
        float metallic;
        float roughness;
        TextureId albedoMap;
        TextureId normalMap;
        TextureId metallicMap;
        TextureId roughnessMap;
    };

    /// @brief The RenderCamera contains camera data for rendering.
    struct RenderCamera
    {
        glm::mat4 view;
        glm::mat4 project;
    };

    /// @brief The RenderObject contains render object data for rendering.
    struct RenderObject
    {
        MeshId meshId;
        MaterialId materialId;
        glm::mat4 transform;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_TYPES_HPP
