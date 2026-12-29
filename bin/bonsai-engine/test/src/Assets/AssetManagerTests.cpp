#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"
#include "Assets/Model.hpp"
#include "Assets/Texture.hpp"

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
        _assetManager.reset();
    }

protected:
    std::unique_ptr<Bonsai::AssetManager> _assetManager = nullptr;
};

TEST_F(AssetManagerTests, TestInsertAsset)
{
    Bonsai::AssetHandle<MockAsset> const asset = _assetManager->Insert<MockAsset>();
    EXPECT_NE(_assetManager->Get(asset), nullptr);
}

TEST_F(AssetManagerTests, TestLoadModelAsset)
{
    std::optional<Bonsai::AssetHandle<Bonsai::Model>> const asset = _assetManager->Load<Bonsai::Model>(
        Bonsai::Filesystem::GetResourcePath("resources/assets/cube.obj")
    );
    EXPECT_TRUE(asset.has_value());

    Bonsai::Model const* model = _assetManager->Get(*asset);

    size_t meshCount = 0;
    EXPECT_NE(model->GetMeshes(meshCount), nullptr);
    EXPECT_EQ(meshCount, 1);

    size_t materialCount = 0;
    EXPECT_EQ(model->GetMaterials(materialCount), nullptr);
    EXPECT_EQ(materialCount, 0);

    size_t shapeCount = 0;
    EXPECT_NE(model->GetShapes(shapeCount), nullptr);
    EXPECT_EQ(shapeCount, 1);
}

TEST_F(AssetManagerTests, TestLoadBadModelAsset)
{
    std::optional<Bonsai::AssetHandle<Bonsai::Model>> const asset = _assetManager->Load<Bonsai::Model>(
        Bonsai::Filesystem::GetResourcePath("resources/assets/DOES_NOT_EXIST.obj")
    );
    EXPECT_FALSE(asset.has_value());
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

TEST_F(AssetManagerTests, TestLoadTextureAsset)
{
    std::optional<Bonsai::AssetHandle<Bonsai::Texture>> const asset = _assetManager->Load<Bonsai::Texture>(
        Bonsai::Filesystem::GetResourcePath("resources/assets/awesomeface.png")
    );
    EXPECT_TRUE(asset.has_value());

    Bonsai::Texture const* texture = _assetManager->Get(*asset);
    EXPECT_EQ(texture->GetWidth(), 512);
    EXPECT_EQ(texture->GetHeight(), 512);
    EXPECT_EQ(texture->GetComponents(), 4);
    EXPECT_EQ(texture->GetMipLevels(), 1);
    EXPECT_EQ(texture->GetSupportedMipLevels(), 10);
    EXPECT_EQ(texture->GetColorSpace(), Bonsai::TextureColorSpace::sRGB);

    size_t dataSize = 0;
    EXPECT_NE(texture->GetData(dataSize), nullptr);
    EXPECT_NE(dataSize, 0);
}

TEST_F(AssetManagerTests, TestLoadBadTextureAsset)
{
    std::optional<Bonsai::AssetHandle<Bonsai::Texture>> const asset = _assetManager->Load<Bonsai::Texture>(
        Bonsai::Filesystem::GetResourcePath("resources/assets/DOES_NOT_EXIST.png")
    );
    EXPECT_FALSE(asset.has_value());
}
