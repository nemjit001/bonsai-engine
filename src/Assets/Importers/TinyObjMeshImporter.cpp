#include "TinyObjMeshImporter.hpp"

#define TINYOBJLOADER_IMPLEMENTATION

#include <tiny_obj_loader.h>
#include <Core/Logger.hpp>
#include "Assets/AssetManager.hpp"
#include "Assets/Material.hpp"
#include "Assets/Mesh.hpp"
#include "Assets/Texture.hpp"

namespace Bonsai
{
    std::shared_ptr<Mesh> TinyObjMeshImporter::Import(Filesystem::Path const& path)
    {
        // Get base asset path
        Filesystem::Path const basePath = path.has_parent_path() ? path.parent_path() : Filesystem::Path();

        // Read OBJ file
        tinyobj::ObjReaderConfig config{};
        config.triangulate = true;
        config.triangulation_method = "earcut";

        tinyobj::ObjReader reader{};
        if (!reader.ParseFromFile(path.string(), config))
        {
            SPDLOG_ERROR("Failed to parse wavefront file: {}", path.string());
            if (!reader.Error().empty()) {
                SPDLOG_WARN("Error while reading wavefront file: {}", reader.Error());
            }

            return {};
        }

        if (!reader.Warning().empty()) {
            SPDLOG_WARN("Warning while reading wavefront file: {}", reader.Warning());
        }

        // Get OBJ data
        std::vector<tinyobj::shape_t> const& shapes = reader.GetShapes();
        tinyobj::attrib_t const& attributes = reader.GetAttrib();

        // Read shapes into Bonsai mesh data
        std::vector<Vertex> vertices{};
        std::vector<uint32_t> indices{};
        for (auto const& shape : shapes)
        {
            // Skip loading empty mesh shapes
            if (shape.mesh.num_face_vertices.empty())
            {
                SPDLOG_WARN("Shape {} has 0 faces!", shape.name);
                continue;
            }

            // Read shape face data
            uint32_t faceBaseIndex = 0;
            for (auto const& faceVertexCount : shape.mesh.num_face_vertices)
            {
                // Parse face vertices
                for (uint32_t faceVertexIndex = 0; faceVertexIndex < faceVertexCount; faceVertexIndex++)
                {
                    // Calculate data offsets based on index
                    tinyobj::index_t const& index = shape.mesh.indices[faceBaseIndex + faceVertexIndex];
                    int32_t const vertIndex = index.vertex_index * 3;
                    int32_t const normalIndex = index.normal_index * 3;
                    int32_t const texCoordIndex = index.texcoord_index * 2;
                    
                    // Read in vertex data
                    Vertex vertex{};
                    vertex.position = { attributes.vertices[vertIndex], attributes.vertices[vertIndex + 1], attributes.vertices[vertIndex + 2] };
                    vertex.normal = {}; // Optionally set during import
                    vertex.tangent = {}; // Tangents will be calculated after import
                    vertex.texCoords = {}; // Optionally set during import

                    // Optionally read in vertex normals
                    if (index.normal_index >= 0) {
                       vertex.normal = { attributes.normals[normalIndex + 0], attributes.normals[normalIndex + 1], attributes.normals[normalIndex + 2] };
                    }

                    // Optionally read in vertex texture coords
                    if (index.texcoord_index >= 0) {
                        vertex.texCoords = { attributes.texcoords[texCoordIndex + 0], attributes.texcoords[texCoordIndex + 1] };
                    }

                    // Store vertex data in mesh buffers
                    vertices.push_back(vertex);
                    indices.push_back(static_cast<uint32_t>(indices.size()));
                }

                // Increment base index for next face
                faceBaseIndex += faceVertexCount;
            }
        }

        SPDLOG_TRACE("Imported wavefront mesh shape: (vertices: {} | indices: {})", vertices.size(), indices.size());
        return std::make_shared<Mesh>(vertices, indices);
    }
} // namespace Bonsai
