#pragma once
#ifndef BONSAI_MESH_HPP
#define BONSAI_MESH_HPP

#include <vector>
#include <Math/Math.hpp>
#include "Assets/Asset.hpp"

namespace Bonsai
{
    /// @brief Static vertex layout for Bonsai meshes.
    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec3 tangent;
        glm::vec2 texCoords;
    };

    /// @brief The Mesh class represents a host-side Bonsai static mesh asset.
    class Mesh final : public Asset<Mesh>
    {
    public:
        using IndexType = uint32_t;

        Mesh(std::vector<Vertex> const& vertices = {}, std::vector<IndexType> const& indices = {})
            : _vertices(vertices), _indices(indices) {}

        /// @brief Get the stored vertices for the mesh.
        /// @param outCount Ouput vertex count.
        /// @return A pointer to the mesh vertices.
        Vertex const* GetVertices(size_t& outCount) const;

        /// @brief Get the stored indices for the mesh.
        /// @param outCount Ouput index count.
        /// @return A pointer to the mesh indices.
        IndexType const* GetIndices(size_t& outCount) const;

    private:
        std::vector<Vertex> _vertices;
        std::vector<IndexType> _indices;
    };
} // namespace Bonsai

#endif //BONSAI_MESH_HPP
