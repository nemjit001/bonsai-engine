#include <optional>
#include <gtest/gtest.h>
#include "Rendering/Renderer/ShaderCache.hpp"
#include "Rendering/Fixtures/RenderTests.hpp"

class ShaderCacheTests : public Bonsai::Test::RenderTests
{
public:
    virtual void SetUp() override
    {
        Bonsai::Test::RenderTests::SetUp();

        _shaderCache = Bonsai::ShaderCache::Create(_graphicsDevice);
        ASSERT_TRUE(_shaderCache.has_value());
    }

    virtual void TearDown() override
    {
        _shaderCache.reset();

        Bonsai::Test::RenderTests::TearDown();
    }

protected:
    std::optional<Bonsai::ShaderCache> _shaderCache = {};
};

TEST_F(ShaderCacheTests, TestCreateAndRetrieveDescriptorSetLayout)
{
    Bonsai::GraphicsDescriptorSetLayoutBinding bindings[] = {
        { 0, Bonsai::GraphicsDescriptorType_StorageBuffer, 1, Bonsai::GraphicsShaderStage_Compute, nullptr },
    };

    Bonsai::GraphicsDescriptorSetLayoutDesc descriptorSetLayoutDesc{};
    descriptorSetLayoutDesc.bindingCount = std::size(bindings);
    descriptorSetLayoutDesc.bindings = bindings;

    EXPECT_TRUE(_shaderCache->InsertDescriptorSetLayout("descriptor_set_layout", descriptorSetLayoutDesc));
    EXPECT_NE(_shaderCache->GetDescriptorSetLayout("descriptor_set_layout"), nullptr);
}

TEST_F(ShaderCacheTests, TestCreateAndRetrievePipelineLayout)
{
    Bonsai::GraphicsDescriptorSetLayoutBinding bindings[] = {
        { 0, Bonsai::GraphicsDescriptorType_StorageBuffer, 1, Bonsai::GraphicsShaderStage_Compute, nullptr },
    };

    Bonsai::GraphicsDescriptorSetLayoutDesc descriptorSetLayoutDesc{};
    descriptorSetLayoutDesc.bindingCount = std::size(bindings);
    descriptorSetLayoutDesc.bindings = bindings;

    EXPECT_TRUE(_shaderCache->InsertDescriptorSetLayout("descriptor_set_layout", descriptorSetLayoutDesc));
    EXPECT_NE(_shaderCache->GetDescriptorSetLayout("descriptor_set_layout"), nullptr);

    Bonsai::GraphicsDescriptorSetLayout* descriptorSetLayouts[] = { _shaderCache->GetDescriptorSetLayout("descriptor_set_layout").Get() };
    Bonsai::GraphicsPipelineLayoutDesc pipelineLayoutDesc{};
    pipelineLayoutDesc.descriptorSetLayoutCount = std::size(descriptorSetLayouts);
    pipelineLayoutDesc.descriptorSetLayouts = descriptorSetLayouts;

    EXPECT_TRUE(_shaderCache->InsertPipelineLayout("pipeline_layout", pipelineLayoutDesc));
    EXPECT_NE(_shaderCache->GetPipelineLayout("pipeline_layout"), nullptr);
}
