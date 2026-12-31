#include "WavefrontModelLoader.hpp"

#define TINYOBJLOADER_IMPLEMENTATION

#include <cassert>
#include <Core/Logger.hpp>
#include <tiny_obj_loader.h>

namespace Bonsai
{
    /// @brief Convert a tiny obj material to a Bonsai material.
    /// @param loadContext Asset load context.
    /// @param inMaterial tinyobj Material to convert.
    /// @return The equivalent Bonsai material.
    static Material FromTinyObjMaterial(AssetLoadContext const& loadContext, tinyobj::material_t const& inMaterial)
    {
        // Get material params
        glm::vec4 const albedo{ inMaterial.diffuse[0], inMaterial.diffuse[1], inMaterial.diffuse[2], inMaterial.dissolve };
        float const metallic = inMaterial.metallic;
        float const roughness = inMaterial.roughness;
        float const alphaCutoff = 0.5F;
        bool const useTransparency = inMaterial.dissolve < 1.0F;

        // Load albedo map
        std::optional<AssetHandle<Texture>> albedoMap = std::nullopt;
        if (!inMaterial.diffuse_texname.empty())
        {
            Filesystem::Path const path = Filesystem::weakly_canonical(loadContext.basePath / inMaterial.diffuse_texname);
            albedoMap = loadContext.assetManager->Load<Texture>(path);
        }

        // Load normal map
        std::optional<AssetHandle<Texture>> normalMap = std::nullopt;
        if (!inMaterial.normal_texname.empty())
        {
            Filesystem::Path const path = Filesystem::weakly_canonical(loadContext.basePath / inMaterial.normal_texname);
            albedoMap = loadContext.assetManager->Load<Texture>(path);
        }

        // NOTE(nemjit001): Wavefront materials don't support packed metallic roughness PBR data, so loading is skipped.
        return Material {
            albedo,
            metallic,
            roughness,
            alphaCutoff,
            useTransparency,
            albedoMap,
            normalMap,
        };
    }

    std::unique_ptr<TypeErasedAsset> WavefrontModelLoader::LoadTypeErased(
        AssetLoadContext const& loadContext,
        Filesystem::Path const& path,
        [[maybe_unused]] std::optional<std::string_view> const& subresource
    ) const
    {
        BONSAI_LOG_TRACE("Loading wavefront file: \"{}\"", path.string());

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

        // Read material data
        auto const& objMaterials = reader.GetMaterials();
        std::vector<AssetHandle<Material>> materials;
        for (auto const& objMaterial : objMaterials)
        {
            AssetHandle<Material> const material = loadContext.assetManager->Insert<Material>(FromTinyObjMaterial(loadContext, objMaterial));
            materials.push_back(material);
        }

        // Read shape data
        auto const& objShapes = reader.GetShapes();
        auto const& objAttrib = reader.GetAttrib();
        std::vector<AssetHandle<Mesh>> meshes;
        std::vector<Shape> shapes;
        for (auto const& objShape : objShapes)
        {
            BONSAI_LOG_TRACE("Processing wavefront shape {}", objShape.name);

            // Set up vertex and index buffers
            std::vector<Vertex> vertices;
            std::vector<Mesh::IndexType> indices;

            // Read in face data
            size_t faceIdx = 0;
            size_t baseIndex = 0;
            int32_t activeMaterialId = objShape.mesh.material_ids[faceIdx];
            for (auto const& numFaceVertices : objShape.mesh.num_face_vertices)
            {
                assert(numFaceVertices == 3 && "Wavefront mesh is not triangulated!");

                // Store each new mesh by material id
                int32_t const materialId = objShape.mesh.material_ids[faceIdx];
                if (activeMaterialId != materialId)
                {
                    BONSAI_LOG_TRACE("Splitting wavefront shape {} by material", objShape.name);

                    // Set up mesh and material assets
                    AssetHandle<Mesh> const mesh = loadContext.assetManager->Insert<Mesh>(vertices, indices);
                    std::optional<AssetHandle<Material>> const material = activeMaterialId < 0 ?
                        std::nullopt : std::optional(materials[activeMaterialId]);

                    // Store mesh and shape data
                    std::string const shapeName = objShape.name + "_" + std::to_string(materialId);
                    meshes.push_back(mesh);
                    shapes.push_back(Shape {
                        shapeName,
                        mesh,
                        material,
                    });

                    // Update load state
                    vertices.clear();
                    indices.clear();
                    activeMaterialId = materialId;
                }

                // Create vertices
                for (size_t i = 0; i < numFaceVertices; i++)
                {
                    // Read index data
                    tinyobj::index_t const& index = objShape.mesh.indices[baseIndex + i];
                    assert(index.normal_index >= 0 && index.texcoord_index >= 0 && "Wavefront shape does not have normal or texture data!");
                    size_t const vertexIdx = index.vertex_index * 3;
                    size_t const normalIdx = index.normal_index * 3;
                    size_t const texCoordIdx = index.texcoord_index * 2;

                    // Read vertex data
                    glm::vec3 const position{ objAttrib.vertices[vertexIdx], objAttrib.vertices[vertexIdx + 1], objAttrib.vertices[vertexIdx + 2] };
                    glm::vec3 const normal{ objAttrib.normals[normalIdx], objAttrib.normals[normalIdx + 1], objAttrib.normals[normalIdx + 2] };
                    glm::vec2 const texCoord{ objAttrib.texcoords[texCoordIdx], objAttrib.texcoords[texCoordIdx + 1] };

                    // Store mesh data
                    vertices.push_back(Vertex{
                        position,
                        normal,
                        normal, /* tangent (filled to have at least *something* here) */
                        texCoord,
                    });
                    indices.push_back(static_cast<Mesh::IndexType>(indices.size()));
                }

                // Increment face index
                faceIdx++;
                baseIndex += numFaceVertices;
            }

            // Set up mesh and material assets
            AssetHandle<Mesh> const mesh = loadContext.assetManager->Insert<Mesh>(vertices, indices);
            std::optional<AssetHandle<Material>> const material = activeMaterialId < 0 ?
                std::nullopt : std::optional(materials[activeMaterialId]);

            // Store mesh and shape data
            meshes.push_back(mesh);
            shapes.push_back(Shape {
                objShape.name,
                mesh,
                material,
            });
        }

        BONSAI_LOG_TRACE("Finished loading model asset");
        return std::make_unique<Model>(meshes, materials, shapes);
    }

    std::string_view const* WavefrontModelLoader::GetSupportedExtensions(size_t& outCount) const
    {
        outCount = SupportedExtensions.size();
        return SupportedExtensions.data();
    }
} // namespace Bonsai
