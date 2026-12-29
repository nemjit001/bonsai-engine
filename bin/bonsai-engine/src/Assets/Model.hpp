#pragma once
#ifndef BONSAI_MODEL_HPP
#define BONSAI_MODEL_HPP

#include <string>
#include <optional>
#include <vector>
#include "Assets/Asset.hpp"
#include "Assets/Material.hpp"
#include "Assets/Mesh.hpp"

namespace Bonsai
{
    /// @brief The Shape struct represents a loose model part.
    struct Shape
    {
        std::string name;
        std::optional<AssetHandle<Mesh>> mesh;
        std::optional<AssetHandle<Material>> material;
    };

    /// @brief The Model class represents a host-side model asset that links meshes and materials.
    class Model final : public Asset<Model>
    {
    public:
        Model(
            std::vector<AssetHandle<Mesh>> const& meshes = {},
            std::vector<AssetHandle<Material>> const& materials = {},
            std::vector<Shape> const& shapes = {}
        );

        /// @brief Get the stored meshes for the model.
        /// @param outCount Output mesh count.
        /// @return A pointer to the model meshes.
        AssetHandle<Mesh> const* GetMeshes(size_t& outCount) const;

        /// @brief Get the stored materials for the model.
        /// @param outCount Output material count.
        /// @return A pointer to the model materials.
        AssetHandle<Material> const* GetMaterials(size_t& outCount) const;

        /// @brief Get the stored shapes for the model.
        /// @param outCount Output shape count.
        /// @return A pointer to the model shapes.
        Shape const* GetShapes(size_t& outCount) const;

    private:
        std::vector<AssetHandle<Mesh>> _meshes;
        std::vector<AssetHandle<Material>> _materials;
        std::vector<Shape> _shapes;
    };
} // namespace Bonsai

#endif //BONSAI_MODEL_HPP
