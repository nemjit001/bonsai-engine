#include <gtest/gtest.h>
#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"

class TestAsset : public Bonsai::AssetType
{
public:
    explicit TestAsset(int foo)
        : foo(foo) {}

    int foo = 0;
};

TEST(AssetManagerTests, TestCreateAsset)
{
    Bonsai::AssetManager assetManager{};
    Bonsai::AssetHandle<TestAsset> testAsset = assetManager.Create<TestAsset>(42);
    ASSERT_TRUE(testAsset.IsValid());
    ASSERT_EQ(testAsset.GetPath(), std::nullopt);

    auto testAssetPtr = testAsset.GetAsset();
    ASSERT_NE(testAssetPtr, nullptr);
    ASSERT_EQ(testAssetPtr->foo, 42);
}

TEST(AssetManagerTests, TestCreateMultipleAssets)
{
    Bonsai::AssetManager assetManager{};
    Bonsai::AssetHandle<TestAsset> testAsset32 = assetManager.Create<TestAsset>(32);
    Bonsai::AssetHandle<TestAsset> testAsset64 = assetManager.Create<TestAsset>(64);
    ASSERT_TRUE(testAsset32.IsValid());
    ASSERT_TRUE(testAsset64.IsValid());
    ASSERT_NE(testAsset32.GetAsset(), testAsset64.GetAsset());

    ASSERT_NE(testAsset32.GetAsset(), nullptr);
    ASSERT_EQ(testAsset32.GetAsset()->foo, 32);

    ASSERT_NE(testAsset64.GetAsset(), nullptr);
    ASSERT_EQ(testAsset64.GetAsset()->foo, 64);
}

TEST(AssetManagerTests, TestTryFindInvalidAsset)
{
    Bonsai::AssetManager assetManager{};
    Bonsai::AssetHandle<TestAsset> nullAsset{};
    ASSERT_EQ(assetManager.GetAssetById<TestAsset>(nullAsset.GetAssetId()), nullptr);
}

TEST(AssetManagerTests, TestLoadSameAssetTwice)
{
    Bonsai::AssetManager assetManager{};
    Bonsai::Filesystem::Path const assetPath = Bonsai::Filesystem::GetResourcePath("resources/assets/cube.obj");

    Bonsai::AssetHandle<Bonsai::Mesh> const meshHandle = assetManager.Load<Bonsai::Mesh>(assetPath);
    ASSERT_TRUE(meshHandle.IsValid());
    ASSERT_EQ(meshHandle.GetPath(), assetPath);

    Bonsai::AssetHandle<Bonsai::Mesh> const secondMeshHandle = assetManager.Load<Bonsai::Mesh>(assetPath);
    ASSERT_TRUE(secondMeshHandle.IsValid());
    ASSERT_EQ(secondMeshHandle.GetPath(), assetPath);
    ASSERT_EQ(meshHandle, secondMeshHandle);
}
