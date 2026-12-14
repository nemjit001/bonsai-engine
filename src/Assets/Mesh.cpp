#include "Mesh.hpp"

#include "Assets/AssetImporter.hpp"
#include "Assets/AssetManager.hpp"
#include "Assets/Importers/TinyObjMeshImporter.hpp"

namespace Bonsai
{
    template<>
    std::shared_ptr<Mesh> AssetImporter<Mesh>::Import(Filesystem::Path const& path)
    {
        Filesystem::Path const extension = path.extension();
        if (extension == ".obj") {
            return TinyObjMeshImporter::Import(path);
        }

        return {};
    }

    Mesh::Mesh(
        std::vector<Vertex> const& vertices,
        std::vector<uint32_t> const& indices
    )
        :
        _vertices(vertices),
        _indices(indices)
    {
        //
    }
} // namespace Bonsai
