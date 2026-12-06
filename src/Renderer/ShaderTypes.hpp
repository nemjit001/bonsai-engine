#pragma once
#ifndef BONSAI_SHADER_TYPES_HPP
#define BONSAI_SHADER_TYPES_HPP

#include <cstdint>
#include <Math/Math.hpp>

namespace Bonsai::Shader
{
    /// @brief Unused resource binding ID.
    static constexpr uint32_t UNUSED_RESOURCE_ID = ~0u;

    /// @brief Texture binding shader data.
    struct TextureBinding
    {
        alignas(4) uint32_t samplerId;
        alignas(4) uint32_t textureId;
    };

    /// @brief The Camera is a shader type that contains camera data.
    struct Camera
    {
        alignas(16) glm::mat4 viewProjectMatrix;
    };

    /// @brief The Mesh is a shader type that contains mesh data.
    struct Mesh
    {
        alignas(4) uint32_t subMeshOffset;
        alignas(4) uint32_t subMeshCount;
        alignas(4) uint32_t materialOffset;
        alignas(4) uint32_t materialCount;
    };

    /// @brief The SubMesh is a shader type that contains sub-mesh data.
    struct SubMesh
    {
        alignas(4) uint32_t materialId;
        alignas(4) uint32_t vertexOffset;
        alignas(4) uint32_t indexOffset;
        alignas(4) uint32_t vertexCount;
        alignas(4) uint32_t indexCount;
    };

    /// @brief The Material is a shader type that contains material data.
    struct Material
    {
        alignas(16) glm::vec3 albedo;
        alignas(4) float metallic;
        alignas(4) float roughness;
        alignas(4) TextureBinding albedoMap;
        alignas(4) TextureBinding normalMap;
        alignas(4) TextureBinding metallicMap;
        alignas(4) TextureBinding roughnessMap;
    };

    /// @brief The RenderObject is a shader type that contains render object data.
    struct RenderObject
    {
        alignas(16) glm::mat4 modelMatrix;
        alignas(16) glm::mat4 normalMatrix;
    };

    /// @brief Constant draw parameters.
    struct DrawParams
    {
        alignas(4) uint32_t cameraId;
        alignas(4) uint32_t meshId;
        alignas(4) uint32_t subMeshId;
        alignas(4) uint32_t objectId;
    };
} // namespace Bonsai::Shader

#endif //BONSAI_OBJECT_TRANSFROM_HPP
