#include "Mesh.hpp"

#include "Assets/AssetImporter.hpp"
#include "Assets/AssetManager.hpp"
#include "Assets/Importers/TinyObjMeshImporter.hpp"

namespace Bonsai
{
    template<>
    std::shared_ptr<Mesh> AssetImporter<Mesh>::Import(AssetManager& assetManager, Filesystem::Path const& path)
    {
        Filesystem::Path const extension = path.extension();
        if (extension == ".obj") {
            return TinyObjMeshImporter::Import(assetManager, path);
        }

        return {};
    }

    Mesh::Mesh(
        std::vector<Vertex> const& vertices,
        std::vector<uint32_t> const& indices,
        std::vector<SubMesh> const& subMeshes,
        std::vector<AssetHandle<Material>> const& materials
    )
        :
        _vertices(vertices),
        _indices(indices),
        _subMeshes(subMeshes),
        _materials(materials)
    {
        //
    }
} // namespace Bonsai
