#pragma once
#ifndef BONSAI_TINY_OBJ_MESH_IMPORTER_HPP
#define BONSAI_TINY_OBJ_MESH_IMPORTER_HPP

#include <memory>
#include <Core/Filesystem.hpp>

namespace Bonsai
{
    class AssetManager;
    class Mesh;

    /// @brief Mesh importer for wavefront mesh assets. Imports OBJ meshes using TinyObjLoader.
    class TinyObjMeshImporter
    {
    private:
        TinyObjMeshImporter() = default;

    public:
        /// @brief Import a mesh using TinyObjLoader.
        /// @param assetManager Asset manager to use for dependent asset loading.
        /// @param path Path to the asset to import.
        /// @return The imported Bonsai mesh.
        static std::shared_ptr<Mesh> Import(AssetManager& assetManager, Filesystem::Path const& path);
    };
} // namespace Bonsai

#endif //BONSAI_TINY_OBJ_MESH_IMPORTER_HPP
