#include <optional>
#include <gtest/gtest.h>
#include "Assets/AssetManager.hpp"
#include "Assets/Material.hpp"
#include "Rendering/Renderer/MaterialCache.hpp"
#include "Rendering/Fixtures/RenderTests.hpp"

class MaterialCacheTests : public Bonsai::Test::RenderTests
{
public:
    virtual void SetUp() override
    {
        Bonsai::Test::RenderTests::SetUp();

        _materialCache = Bonsai::MaterialCache::Create(_graphicsDevice);
        ASSERT_TRUE(_materialCache.has_value());
    }

    virtual void TearDown() override
    {
        _materialCache.reset();

        Bonsai::Test::RenderTests::TearDown();
    }

protected:
    Bonsai::AssetManager _assetManager = {};
    std::optional<Bonsai::MaterialCache> _materialCache = {};
};

TEST_F(MaterialCacheTests, TestAddMaterialToCache)
{
    Bonsai::AssetHandle<Bonsai::Material> const material = [this](){
        Bonsai::AssetHandle<Bonsai::Material> const material = _assetManager.Create<Bonsai::Material>(glm::vec3{ 0.5F, 0.5F, 0.5F }, 0.0F, 1.0F);
        EXPECT_TRUE(material.IsValid());
        return material;
    }();

    Bonsai::MaterialId const materialId = _materialCache->AddMaterial(material);
    EXPECT_NE(materialId, Bonsai::INVALID_MATERIAL_ID);
}

TEST_F(MaterialCacheTests, TestAddSameMaterialTwice)
{
    Bonsai::AssetHandle<Bonsai::Material> const material = [this](){
        Bonsai::AssetHandle<Bonsai::Material> const material = _assetManager.Create<Bonsai::Material>(glm::vec3{ 0.5F, 0.5F, 0.5F }, 0.0F, 1.0F);
        EXPECT_TRUE(material.IsValid());
        return material;
    }();

    Bonsai::MaterialId const materialId = _materialCache->AddMaterial(material);
    EXPECT_NE(materialId, Bonsai::INVALID_MATERIAL_ID);
    EXPECT_EQ(materialId, _materialCache->AddMaterial(material));
}
