#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"

class MockAsset : public Bonsai::Asset<MockAsset>{};

class AssetManagerTests : public testing::Test
{
public:
    virtual void SetUp() override
    {
        _assetManager = Bonsai::AssetManager::Create();
        ASSERT_NE(_assetManager, nullptr);
    }

    virtual void TearDown() override
    {
        delete _assetManager;
    }

protected:
    Bonsai::AssetManager* _assetManager = nullptr;
};

TEST_F(AssetManagerTests, TestInsertAsset)
{
    Bonsai::AssetHandle<MockAsset> const asset = _assetManager->Insert<MockAsset>();
    EXPECT_NE(_assetManager->Get(asset), nullptr);
}

TEST_F(AssetManagerTests, TestLoadMeshAsset)
{
    std::optional<Bonsai::AssetHandle<Bonsai::Mesh>> const asset = _assetManager->Load<Bonsai::Mesh>(
        Bonsai::Filesystem::GetResourcePath("resources/assets/cube.obj"),
        "Cube"
    );
    EXPECT_TRUE(asset.has_value());

    Bonsai::Mesh const* mesh = _assetManager->Get(*asset);
    size_t vertexCount = 0;
    EXPECT_NE(mesh->GetVertices(vertexCount), nullptr);
    EXPECT_EQ(vertexCount, 36);

    size_t indexCount = 0;
    EXPECT_NE(mesh->GetIndices(indexCount), nullptr);
    EXPECT_EQ(indexCount, 36);
}

TEST_F(AssetManagerTests, TestLoadBadMeshAsset)
{
    std::optional<Bonsai::AssetHandle<Bonsai::Mesh>> const asset = _assetManager->Load<Bonsai::Mesh>(
        Bonsai::Filesystem::GetResourcePath("resources/assets/DOES_NOT_EXIST.obj"),
        "Cube"
    );
    EXPECT_FALSE(asset.has_value());
}

TEST_F(AssetManagerTests, TestLoadBadMeshSubresource)
{
    std::optional<Bonsai::AssetHandle<Bonsai::Mesh>> const asset = _assetManager->Load<Bonsai::Mesh>(
        Bonsai::Filesystem::GetResourcePath("resources/assets/cube.obj"),
        std::nullopt
    );
    EXPECT_FALSE(asset.has_value());
}
