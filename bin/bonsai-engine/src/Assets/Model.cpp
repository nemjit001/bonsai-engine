#include "Model.hpp"

namespace Bonsai
{
    Model::Model(
        std::vector<AssetHandle<Mesh>> const& meshes,
        std::vector<AssetHandle<Material>> const& materials,
        std::vector<Shape> const& shapes
    )
        :
        _meshes(meshes),
        _materials(materials),
        _shapes(shapes)
    {
        //
    }

    AssetHandle<Mesh> const* Model::GetMeshes(size_t& outCount) const
    {
        outCount = _meshes.size();
        return _meshes.data();
    }

    AssetHandle<Material> const* Model::GetMaterials(size_t& outCount) const
    {
        outCount = _materials.size();
        return _materials.data();
    }

    Shape const* Model::GetShapes(size_t& outCount) const
    {
        outCount = _shapes.size();
        return _shapes.data();
    }
} // namespace Bonsai
