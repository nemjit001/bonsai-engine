#include <optional>
#include <gtest/gtest.h>
#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"
#include "Renderer/GeometryCache.hpp"
#include "MockGraphicsDevice.hpp"

class GeometryCacheTests : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        _graphicsDevice = new Bonsai::Test::MockGraphicsDevice();
        _geometryCache = Bonsai::GeometryCache::Create(_graphicsDevice);
        EXPECT_TRUE(_geometryCache.has_value());
    }

    static void TearDownTestSuite()
    {
        _geometryCache.reset();
        delete _graphicsDevice;
    }

    // Clean up after each test case
    void Cleanup()
    {
        _geometryCache->Clear();
    }

protected:
    inline static Bonsai::Test::MockGraphicsDevice* _graphicsDevice = nullptr;
    inline static std::optional<Bonsai::GeometryCache> _geometryCache = {};
};

TEST_F(GeometryCacheTests, TestAddMeshWithSubMesh)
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
    Bonsai::MeshId const meshId = _geometryCache->AddMesh(mesh);
    EXPECT_EQ(meshId, 0);

    Cleanup();
}

TEST_F(GeometryCacheTests, TestAddSameMeshTwice)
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
    Bonsai::MeshId const meshId = _geometryCache->AddMesh(mesh);
    EXPECT_EQ(meshId, 0);
    EXPECT_EQ(_geometryCache->AddMesh(mesh), meshId);

    Cleanup();
}

TEST_F(GeometryCacheTests, TestAddMeshInFitRangeSubMesh)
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
    Bonsai::MeshId const meshIdA = _geometryCache->AddMesh(meshA);
    size_t const meshBufferSize = _geometryCache->GetMeshBufferSize();
    size_t const subMeshBufferSize = _geometryCache->GetSubMeshBufferSize();
    EXPECT_EQ(meshIdA, 0);

    // Expect mesh B to fit into place cleared by removing mesh A
    _geometryCache->RemoveMesh(meshA);
    Bonsai::MeshId const meshIdB = _geometryCache->AddMesh(meshB);
    EXPECT_EQ(meshIdB, meshIdA);
    EXPECT_EQ(_geometryCache->GetMeshBufferSize(), meshBufferSize);
    EXPECT_EQ(_geometryCache->GetSubMeshBufferSize(), subMeshBufferSize);

    Cleanup();
}
