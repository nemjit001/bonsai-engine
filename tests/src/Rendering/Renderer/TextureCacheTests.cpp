#include <optional>
#include <gtest/gtest.h>
#include "Core/Filesystem.hpp"
#include "Assets/AssetManager.hpp"
#include "Assets/Texture.hpp"
#include "Rendering/Renderer/TextureCache.hpp"
#include "Rendering/Fixtures/RenderTests.hpp"

class TextureCacheTests : public Bonsai::Test::RenderTests
{
public:
    virtual void SetUp() override
    {
        Bonsai::Test::RenderTests::SetUp();

        _textureCache = Bonsai::TextureCache::Create(_graphicsDevice);
        ASSERT_TRUE(_textureCache.has_value());
    }

    virtual void TearDown() override
    {
        _textureCache.reset();

        Bonsai::Test::RenderTests::TearDown();
    }

protected:
    Bonsai::AssetManager _assetManager = {};
    std::optional<Bonsai::TextureCache> _textureCache = {};
};

TEST_F(TextureCacheTests, TestAddTextureToCache)
{
    Bonsai::AssetHandle<Bonsai::Texture> texture = _assetManager.Load<Bonsai::Texture>(Bonsai::Filesystem::GetResourcePath("resources/assets/awesomeface.png"));
    EXPECT_TRUE(texture.IsValid());

    Bonsai::SamplerId const samplerId = _textureCache->AddSamplerConfig(texture->GetSamplerConfig());
    EXPECT_NE(samplerId, Bonsai::INVALID_SAMPLER_ID);

    Bonsai::TextureId const textureId = _textureCache->AddTexture(texture);
    EXPECT_NE(textureId, Bonsai::INVALID_TEXTURE_ID);
}

TEST_F(TextureCacheTests, TestAddSameTextureAndSamplerTwice)
{
    Bonsai::AssetHandle<Bonsai::Texture> texture = _assetManager.Load<Bonsai::Texture>(Bonsai::Filesystem::GetResourcePath("resources/assets/awesomeface.png"));
    EXPECT_TRUE(texture.IsValid());

    Bonsai::SamplerId const samplerId = _textureCache->AddSamplerConfig(texture->GetSamplerConfig());
    EXPECT_NE(samplerId, Bonsai::INVALID_SAMPLER_ID);
    EXPECT_EQ(samplerId, _textureCache->AddSamplerConfig(texture->GetSamplerConfig()));

    Bonsai::TextureId const textureId = _textureCache->AddTexture(texture);
    EXPECT_NE(textureId, Bonsai::INVALID_TEXTURE_ID);
    EXPECT_EQ(textureId, _textureCache->AddTexture(texture));
}

TEST_F(TextureCacheTests, TestSamplerConfigsOccupyDifferentSlots)
{
    Bonsai::TextureSamplerConfig linearSamplerConfig{};
    linearSamplerConfig.filterMode = Bonsai::GraphicsFilter_Linear;

    Bonsai::SamplerId const linearSamplerId = _textureCache->AddSamplerConfig(linearSamplerConfig);
    EXPECT_NE(linearSamplerId, Bonsai::INVALID_SAMPLER_ID);

    Bonsai::TextureSamplerConfig nearestSamplerConfig{};
    nearestSamplerConfig.filterMode = Bonsai::GraphicsFilter_Nearest;

    Bonsai::SamplerId const nearestSamplerId = _textureCache->AddSamplerConfig(nearestSamplerConfig);
    EXPECT_NE(nearestSamplerId, Bonsai::INVALID_SAMPLER_ID);

    EXPECT_NE(linearSamplerId, nearestSamplerId);
}
