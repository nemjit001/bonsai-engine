#include "WavefrontMeshLoader.hpp"

#define TINYOBJLOADER_IMPLEMENTATION

#include <cassert>
#include <Core/Logger.hpp>
#include <tiny_obj_loader.h>

namespace Bonsai
{ 
    std::string_view const* WavefrontMeshLoader::GetSupportedExtensions(size_t& outCount) const
    {
        outCount = SupportedExtensions.size();
        return SupportedExtensions.data();
    }

    std::unique_ptr<TypeErasedAsset> WavefrontMeshLoader::LoadTypeErased(Filesystem::Path const& path, std::optional<std::string_view> const& subresource) const
    {
        BONSAI_LOG_TRACE("Loading wavefront file: \"{}\"", path.string());

        // Check if a valid subresource was provided
        if (!subresource.has_value())
        {
            BONSAI_LOG_ERROR("Cannot load mesh without a valid subresource name!");
            return {};
        }

        tinyobj::ObjReaderConfig config{};
        config.triangulate = true;
        config.triangulation_method = "earcut";

        // Read file from disk
        tinyobj::ObjReader reader;
        if (!reader.ParseFromFile(path.string(), config))
        {
            BONSAI_LOG_ERROR("Failed to parse wavefront file");
            if (!reader.Error().empty()) {
                BONSAI_LOG_ERROR("{}", reader.Error());
            }

            return {};
        }

        if (!reader.Warning().empty()) {
            BONSAI_LOG_WARN("{}", reader.Warning());
        }

        // Get shape data
        auto const& shapes = reader.GetShapes();
        auto const& attrib = reader.GetAttrib();

        // Find target shape
        auto const& shape = std::find_if(shapes.begin(), shapes.end(), [&subresource](tinyobj::shape_t const& shape) {
            return shape.name == subresource.value();
        });

        if (shape == shapes.end())
        {
            BONSAI_LOG_ERROR("Failed to find target subresource \"{}\" in \"{}\"", subresource.value(), path.string());
            return {};
        }

        // Read requested shape
        std::vector<Vertex> vertices{};
        std::vector<Mesh::IndexType> indices{};
        size_t baseIndex = 0;
        for (auto const& faceVertices : shape->mesh.num_face_vertices)
        {
            assert(faceVertices == 3 && "Input OBJ mesh was not triangulated!");
            for (size_t i = 0; i < faceVertices; i++)
            {
                // Get vertex indices
                auto const& index = shape->mesh.indices[baseIndex + i];
                size_t const vertexIdx = index.vertex_index * 3;
                size_t const normalIdx = index.normal_index * 3;
                size_t const texCoordIdx = index.texcoord_index * 2;

                // Read vertex data
                glm::vec3 const position{ attrib.vertices[vertexIdx], attrib.vertices[vertexIdx + 1], attrib.vertices[vertexIdx + 2] };
                glm::vec3 const normal{ attrib.normals[normalIdx], attrib.normals[normalIdx + 1], attrib.normals[normalIdx + 2] };
                glm::vec2 const texCoords{ attrib.texcoords[texCoordIdx], attrib.texcoords[texCoordIdx + 1]};

                // Create vertex
                Vertex const vertex {
                    position,
                    normal,
                    glm::vec3{}, // Tangent is set during mesh post-processing
                    texCoords,
                };

                // Push vertex and index data
                vertices.push_back(vertex);
                indices.push_back(static_cast<Mesh::IndexType>(indices.size()));
            }

            baseIndex += faceVertices;
        }

        BONSAI_LOG_TRACE("Finished loading mesh shape \"{}\" from wavefront file", *subresource);
        return std::make_unique<Mesh>(vertices, indices);
    }
} // namespace Bonsai
