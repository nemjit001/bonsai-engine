#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "Assets/AssetManager.hpp"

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
