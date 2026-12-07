#include <gtest/gtest.h>
#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"
#include "Renderer/GeometryCache.hpp"

TEST(GeometryCacheTests, TestAddMeshWithSubMesh)
{
    Bonsai::AssetManager assetManager{};

    // Set up mesh
    Bonsai::AssetHandle<Bonsai::Mesh> const mesh = [&assetManager](){
        std::vector<Bonsai::Vertex> vertices(6);
        std::vector<uint32_t> indices(6);
        std::vector<Bonsai::SubMesh> submeshes = {
            Bonsai::SubMesh{ 0, 0, 0, 6, 6 },
        };
        std::vector<Bonsai::AssetHandle<Bonsai::Material>> materials(1);

        // Create mesh asset handle
        Bonsai::AssetHandle<Bonsai::Mesh> const mesh = assetManager.Create<Bonsai::Mesh>(vertices, indices, submeshes, materials);
        EXPECT_TRUE(mesh.IsValid());
        return mesh;
    }();

    // Add mesh to geometry cache
    Bonsai::GeometryCache geometryCache{};
    Bonsai::MeshId const meshId = geometryCache.AddMesh(mesh);
    EXPECT_EQ(meshId, 0);
}

TEST(GeometryCacheTests, TestAddMeshTwice)
{
    Bonsai::AssetManager assetManager{};

    // Set up mesh
    Bonsai::AssetHandle<Bonsai::Mesh> const mesh = [&assetManager](){
        std::vector<Bonsai::Vertex> vertices(6);
        std::vector<uint32_t> indices(6);
        std::vector<Bonsai::SubMesh> submeshes = {
            Bonsai::SubMesh{ 0, 0, 0, 6, 6 },
        };
        std::vector<Bonsai::AssetHandle<Bonsai::Material>> materials(1);

        // Create mesh asset handle
        Bonsai::AssetHandle<Bonsai::Mesh> const mesh = assetManager.Create<Bonsai::Mesh>(vertices, indices, submeshes, materials);
        EXPECT_TRUE(mesh.IsValid());
        return mesh;
    }();

    // Add mesh to geometry cache
    Bonsai::GeometryCache geometryCache{};
    Bonsai::MeshId const meshId = geometryCache.AddMesh(mesh);
    EXPECT_EQ(meshId, 0);
    EXPECT_EQ(geometryCache.AddMesh(mesh), meshId);
}

TEST(GeometryCacheTests, TestAddMeshInFitRangeSubMesh)
{
    Bonsai::AssetManager assetManager{};

    // Set up mesh wtih 2 sub meshes
    Bonsai::AssetHandle<Bonsai::Mesh> const meshA = [&assetManager](){
        std::vector<Bonsai::Vertex> vertices(6);
        std::vector<uint32_t> indices(6);
        std::vector<Bonsai::SubMesh> submeshes = {
            Bonsai::SubMesh{ 0, 0, 0, 3, 3 }, // [0, 3]
            Bonsai::SubMesh{ 0, 3, 3, 3, 3 }, // [3, 6]
        };
        std::vector<Bonsai::AssetHandle<Bonsai::Material>> materials(1);

        // Create mesh asset handle
        Bonsai::AssetHandle<Bonsai::Mesh> const mesh = assetManager.Create<Bonsai::Mesh>(vertices, indices, submeshes, materials);
        EXPECT_TRUE(mesh.IsValid());
        return mesh;
    }();

    // Set up mesh with 1 sub mesh
    Bonsai::AssetHandle<Bonsai::Mesh> const meshB = [&assetManager](){
        std::vector<Bonsai::Vertex> vertices(6);
        std::vector<uint32_t> indices(6);
        std::vector<Bonsai::SubMesh> submeshes = {
            Bonsai::SubMesh{ 0, 0, 0, 6, 6 },
        };
        std::vector<Bonsai::AssetHandle<Bonsai::Material>> materials(1);

        // Create mesh asset handle
        Bonsai::AssetHandle<Bonsai::Mesh> const mesh = assetManager.Create<Bonsai::Mesh>(vertices, indices, submeshes, materials);
        EXPECT_TRUE(mesh.IsValid());
        return mesh;
    }();

    // Add meshes to geometry cache
    Bonsai::GeometryCache geometryCache{};
    Bonsai::MeshId const meshIdA = geometryCache.AddMesh(meshA);
    size_t const meshBufferSize = geometryCache.GetMeshBufferSize();
    size_t const subMeshBufferSize = geometryCache.GetSubMeshBufferSize();
    geometryCache.RemoveMesh(meshA);
    EXPECT_EQ(meshIdA, 0);

    Bonsai::MeshId const meshIdB = geometryCache.AddMesh(meshB);
    EXPECT_EQ(meshIdB, meshIdA); // Expect mesh B to fit into place cleared by removing mesh A
    EXPECT_EQ(geometryCache.GetMeshBufferSize(), meshBufferSize);
    EXPECT_EQ(geometryCache.GetSubMeshBufferSize(), subMeshBufferSize);
}

