#include <optional>
#include <gtest/gtest.h>
#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"
#include "Rendering/Renderer/GeometryCache.hpp"
#include "Rendering/Fixtures/RenderTests.hpp"

class GeometryCacheTests : public Bonsai::Test::RenderTests
{
public:
    virtual void SetUp() override
    {
        Bonsai::Test::RenderTests::SetUp();

        _geometryCache = Bonsai::GeometryCache::Create(_graphicsDevice);
        ASSERT_TRUE(_geometryCache.has_value());
    }

    virtual void TearDown() override
    {
        _geometryCache.reset();

        Bonsai::Test::RenderTests::TearDown();
    }

protected:
    Bonsai::AssetManager _assetManager = {};
    std::optional<Bonsai::GeometryCache> _geometryCache = {};
};

TEST_F(GeometryCacheTests, TestAddMeshWithSubMesh)
{
    // Set up mesh
    Bonsai::AssetHandle<Bonsai::Mesh> const mesh = [this](){
        std::vector<Bonsai::Vertex> vertices(6);
        std::vector<uint32_t> indices(6);
        std::vector<Bonsai::SubMesh> submeshes = {
            Bonsai::SubMesh{ 0, 0, 0, 6, 6 },
        };
        std::vector<Bonsai::AssetHandle<Bonsai::Material>> materials(1);

        // Create mesh asset handle
        Bonsai::AssetHandle<Bonsai::Mesh> const mesh = _assetManager.Create<Bonsai::Mesh>(vertices, indices, submeshes, materials);
        EXPECT_TRUE(mesh.IsValid());
        return mesh;
    }();

    // Add mesh to geometry cache
    Bonsai::MeshId const meshId = _geometryCache->AddMesh(mesh);
    EXPECT_NE(meshId, Bonsai::INVALID_MESH_ID);
}

TEST_F(GeometryCacheTests, TestAddSameMeshTwice)
{
    // Set up mesh
    Bonsai::AssetHandle<Bonsai::Mesh> const mesh = [this](){
        std::vector<Bonsai::Vertex> vertices(6);
        std::vector<uint32_t> indices(6);
        std::vector<Bonsai::SubMesh> submeshes = {
            Bonsai::SubMesh{ 0, 0, 0, 6, 6 },
        };
        std::vector<Bonsai::AssetHandle<Bonsai::Material>> materials(1);

        // Create mesh asset handle
        Bonsai::AssetHandle<Bonsai::Mesh> const mesh = _assetManager.Create<Bonsai::Mesh>(vertices, indices, submeshes, materials);
        EXPECT_TRUE(mesh.IsValid());
        return mesh;
    }();

    // Add mesh to geometry cache
    Bonsai::MeshId const meshId = _geometryCache->AddMesh(mesh);
    EXPECT_NE(meshId, Bonsai::INVALID_MESH_ID);
    EXPECT_EQ(meshId, _geometryCache->AddMesh(mesh));
}

TEST_F(GeometryCacheTests, TestAddMeshInFitRangeSubMesh)
{
    Bonsai::AssetManager assetManager{};

    // Set up mesh wtih 2 sub meshes
    Bonsai::AssetHandle<Bonsai::Mesh> const meshA = [this](){
        std::vector<Bonsai::Vertex> vertices(6);
        std::vector<uint32_t> indices(6);
        std::vector<Bonsai::SubMesh> submeshes = {
            Bonsai::SubMesh{ 0, 0, 0, 3, 3 }, // [0, 3]
            Bonsai::SubMesh{ 0, 3, 3, 3, 3 }, // [3, 6]
        };
        std::vector<Bonsai::AssetHandle<Bonsai::Material>> materials(1);

        // Create mesh asset handle
        Bonsai::AssetHandle<Bonsai::Mesh> const mesh = _assetManager.Create<Bonsai::Mesh>(vertices, indices, submeshes, materials);
        EXPECT_TRUE(mesh.IsValid());
        return mesh;
    }();

    // Set up mesh with 1 sub mesh
    Bonsai::AssetHandle<Bonsai::Mesh> const meshB = [this](){
        std::vector<Bonsai::Vertex> vertices(6);
        std::vector<uint32_t> indices(6);
        std::vector<Bonsai::SubMesh> submeshes = {
            Bonsai::SubMesh{ 0, 0, 0, 6, 6 },
        };
        std::vector<Bonsai::AssetHandle<Bonsai::Material>> materials(1);

        // Create mesh asset handle
        Bonsai::AssetHandle<Bonsai::Mesh> const mesh = _assetManager.Create<Bonsai::Mesh>(vertices, indices, submeshes, materials);
        EXPECT_TRUE(mesh.IsValid());
        return mesh;
    }();

    // Add meshes to geometry cache
    Bonsai::MeshId const meshIdA = _geometryCache->AddMesh(meshA);
    size_t const meshBufferSize = _geometryCache->GetMeshBufferSize();
    size_t const subMeshBufferSize = _geometryCache->GetSubMeshBufferSize();
    EXPECT_NE(meshIdA, Bonsai::INVALID_MESH_ID);

    // Expect mesh B to fit into place cleared by removing mesh A
    _geometryCache->RemoveMesh(meshA);
    Bonsai::MeshId const meshIdB = _geometryCache->AddMesh(meshB);
    EXPECT_EQ(meshIdB, meshIdA);
    EXPECT_EQ(_geometryCache->GetMeshBufferSize(), meshBufferSize);
    EXPECT_EQ(_geometryCache->GetSubMeshBufferSize(), subMeshBufferSize);
}
