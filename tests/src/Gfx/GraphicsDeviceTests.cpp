#include <gtest/gtest.h>
#include "Gfx/GraphicsDevice.hpp"
#include "Gfx/ShaderCompiler.hpp"
#include "Gfx/Internal/GraphicsTypesInternal.hpp"

class GraphicsDeviceTests : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        // Initialize SDL
        ASSERT_TRUE(SDL_Init(SDL_INIT_VIDEO));

        // Create graphics device
        Bonsai::GraphicsDeviceDesc graphicsDeviceDesc{};
        graphicsDeviceDesc.framesInFlight = 1u;

        _graphicsDevice = Bonsai::GraphicsDevice::TryCreate(graphicsDeviceDesc);
        ASSERT_NE(_graphicsDevice, nullptr);

        // Create shader compiler
        _shaderCompiler = Bonsai::ShaderCompiler::TryCreate();
        ASSERT_NE(_shaderCompiler, nullptr);
    }

    static void TearDownTestSuite()
    {
        // Delete shader compiler and graphics device
        Bonsai::ShaderCompiler::Destroy(_shaderCompiler);
        Bonsai::GraphicsDevice::Destroy(_graphicsDevice);

        // Shut down SDL
        SDL_Quit();
    }

protected:
    inline static Bonsai::GraphicsDevice* _graphicsDevice = nullptr;
    inline static Bonsai::ShaderCompiler* _shaderCompiler = nullptr;
};

TEST_F(GraphicsDeviceTests, TestCreateRefcountedResource)
{
    auto resource = new Bonsai::GraphicsResource();
    ASSERT_EQ(resource->GetRefCount(), 1);
    ASSERT_EQ(resource->AddRef(), 2);
    ASSERT_EQ(resource->ReleaseRef(), 1);
    ASSERT_EQ(resource->ReleaseRef(), 0);
}

TEST_F(GraphicsDeviceTests, TestCreateGraphicsBuffer)
{
    // Attempt to create a storage buffer
    Bonsai::GraphicsBufferDesc bufferDesc{};
    bufferDesc.heapType = Bonsai::GraphicsHeapType_Default;
    bufferDesc.size = 1024u;
    bufferDesc.usage = Bonsai::GraphicsBufferUsage_TransferDst | Bonsai::GraphicsBufferUsage_StorageBuffer;

    auto buffer = _graphicsDevice->CreateBuffer(bufferDesc);
    ASSERT_NE(buffer, nullptr);

    _graphicsDevice->DestroyBuffer(buffer);
}

TEST_F(GraphicsDeviceTests, TestCreateGraphicsTextureAndView)
{
    // Attempt to create a 2D storage texture
    Bonsai::GraphicsTextureDesc textureDesc{};
    textureDesc.heapType = Bonsai::GraphicsHeapType_Default;
    textureDesc.textureType = Bonsai::GraphicsTextureType_2D;
    textureDesc.textureFormat = Bonsai::GraphicsFormat_RGBA32_SFloat;
    textureDesc.width = 1024u;
    textureDesc.height = 1024u;
    textureDesc.depthOrLayers = 1u;
    textureDesc.mipLevels = 1u;
    textureDesc.sampleCount = 1u;
    textureDesc.tilingMode = Bonsai::GraphicsTextureTiling_Optimal;
    textureDesc.usage = Bonsai::GraphicsTextureUsage_TransferDst | Bonsai::GraphicsTextureUsage_StorageImage;

    auto texture = _graphicsDevice->CreateTexture(textureDesc);
    ASSERT_NE(texture, nullptr);

    // Attempt to create a view into the texture
    Bonsai::GraphicsTextureViewDesc textureViewDesc{};
    textureViewDesc.texture = texture;
    textureViewDesc.viewType = Bonsai::GraphicsTextureViewType_2D;
    textureViewDesc.viewFormat = textureDesc.textureFormat;
    textureViewDesc.subresourceRange.aspectMask = Bonsai::GraphicsTextureAspect_Color;
    textureViewDesc.subresourceRange.baseMipLevel = 0;
    textureViewDesc.subresourceRange.levelCount = Bonsai::Graphics::RemainingMipLevels;
    textureViewDesc.subresourceRange.baseArrayLayer = 0;
    textureViewDesc.subresourceRange.layerCount = Bonsai::Graphics::RemainingArrayLayers;

    auto view = _graphicsDevice->CreateTextureView(textureViewDesc);
    ASSERT_NE(view, nullptr);

    _graphicsDevice->DestroyTexture(texture);
    _graphicsDevice->DestroyTextureView(view);
}

TEST_F(GraphicsDeviceTests, TestCreateGraphicsSampler)
{
    // Attempt to create a sampler
    Bonsai::GraphicsSamplerDesc samplerDesc{};
    samplerDesc.magFilter = Bonsai::GraphicsFilter_Linear;
    samplerDesc.minFilter = Bonsai::GraphicsFilter_Linear;
    samplerDesc.mipmapMode = Bonsai::GraphicsSamplerMipmapMode_Linear;
    samplerDesc.addressModeU = Bonsai::GraphicsSamplerAddressMode_Repeat;
    samplerDesc.addressModeV = Bonsai::GraphicsSamplerAddressMode_Repeat;
    samplerDesc.addressModeW = Bonsai::GraphicsSamplerAddressMode_Repeat;
    samplerDesc.maxAnisotropy = 0;
    samplerDesc.compareOp = Bonsai::GraphicsCompareOp_Undefined;
    samplerDesc.minLod = 0.0F;
    samplerDesc.maxLod = Bonsai::Graphics::LODClampNone;
    samplerDesc.mipLodBias = 0.0F;
    samplerDesc.borderColor = Bonsai::GraphicsBorderColor_TransparentBlack_Float;

    auto sampler = _graphicsDevice->CreateSampler(samplerDesc);
    ASSERT_NE(sampler, nullptr);

    _graphicsDevice->DestroySampler(sampler);
}

TEST_F(GraphicsDeviceTests, TestCreateDescriptorSetLayout)
{
    // Set up descriptor set layout bindings
    constexpr Bonsai::GraphicsDescriptorSetLayoutBinding bindings[] = {
        Bonsai::GraphicsDescriptorSetLayoutBinding{ 0, Bonsai::GraphicsDescriptorType_StorageImage, 1, Bonsai::GraphicsShaderStage_AllGraphics, nullptr },
        Bonsai::GraphicsDescriptorSetLayoutBinding{ 1, Bonsai::GraphicsDescriptorType_UniformBuffer, 1, Bonsai::GraphicsShaderStage_AllGraphics, nullptr },
        Bonsai::GraphicsDescriptorSetLayoutBinding{ 2, Bonsai::GraphicsDescriptorType_StorageBuffer, 1, Bonsai::GraphicsShaderStage_AllGraphics, nullptr },
    };

    // Attempt to create a descriptor set
    Bonsai::GraphicsDescriptorSetLayoutDesc descriptorSetLayoutDesc{};
    descriptorSetLayoutDesc.bindingCount = std::size(bindings);
    descriptorSetLayoutDesc.bindings = bindings;

    auto* descriptorSetLayout = _graphicsDevice->CreateDescriptorSetLayout(descriptorSetLayoutDesc);
    ASSERT_NE(descriptorSetLayout, nullptr);

    _graphicsDevice->DestroyDescriptorSetLayout(descriptorSetLayout);
}

TEST_F(GraphicsDeviceTests, TestCreateDescriptorSet)
{
    // Set up descriptor set layout bindings
    constexpr Bonsai::GraphicsDescriptorSetLayoutBinding bindings[] = {
        Bonsai::GraphicsDescriptorSetLayoutBinding{ 0, Bonsai::GraphicsDescriptorType_UniformBuffer, 1, Bonsai::GraphicsShaderStage_AllGraphics, nullptr },
    };

    // Attempt to create a descriptor set
    Bonsai::GraphicsDescriptorSetLayoutDesc descriptorSetLayoutDesc{};
    descriptorSetLayoutDesc.bindingCount = std::size(bindings);
    descriptorSetLayoutDesc.bindings = bindings;

    auto* descriptorSetLayout = _graphicsDevice->CreateDescriptorSetLayout(descriptorSetLayoutDesc);
    ASSERT_NE(descriptorSetLayout, nullptr);

    // Set up buffer
    Bonsai::GraphicsBufferDesc storageBufferDesc{};
    storageBufferDesc.heapType = Bonsai::GraphicsHeapType_Default;
    storageBufferDesc.size = 1024;
    storageBufferDesc.usage = Bonsai::GraphicsBufferUsage_UniformBuffer;

    auto* buffer = _graphicsDevice->CreateBuffer(storageBufferDesc);
    ASSERT_NE(buffer, nullptr);

    // Start a new frame
    Bonsai::FrameContext* frame = _graphicsDevice->StartFrame(nullptr, 0);
    ASSERT_NE(frame, nullptr);

    // Create buffer descriptor set
    Bonsai::GraphicsDescriptorBufferInfo bufferDescriptorInfo{};
    bufferDescriptorInfo.buffer = buffer;
    bufferDescriptorInfo.offset = 0;
    bufferDescriptorInfo.range = Bonsai::Graphics::WholeSize;

    Bonsai::GraphicsDescriptorSetBinding bufferDescriptorBinding{};
    bufferDescriptorBinding.binding = 0;
    bufferDescriptorBinding.arrayElement = 0;
    bufferDescriptorBinding.descriptorCount = 1;
    bufferDescriptorBinding.descriptorType = Bonsai::GraphicsDescriptorType_UniformBuffer;
    bufferDescriptorBinding.bufferInfos = &bufferDescriptorInfo;
    bufferDescriptorBinding.imageInfos = nullptr;
    
    Bonsai::GraphicsDescriptorSetDesc descriptorSetDesc{};
    descriptorSetDesc.descriptorSetLayout = descriptorSetLayout;
    descriptorSetDesc.bindingCount = 1;
    descriptorSetDesc.bindings = &bufferDescriptorBinding;
    
    auto* descriptorSet = _graphicsDevice->CreateDescriptorSet(frame, descriptorSetDesc);
    ASSERT_NE(descriptorSet, nullptr);
    
    _graphicsDevice->SubmitFrame(frame);

    _graphicsDevice->DestroyDescriptorSet(descriptorSet);
    _graphicsDevice->DestroyBuffer(buffer);
    _graphicsDevice->DestroyDescriptorSetLayout(descriptorSetLayout);
}

TEST_F(GraphicsDeviceTests, TestCreateRenderPipeline)
{
    // Compile test shader
    Slang::ComPtr<slang::IBlob> bytecode = _shaderCompiler->CompileShaderFromFile(Bonsai::Filesystem::GetResourcePath("resources/shaders/test_shader.slang"));
    ASSERT_NE(bytecode, nullptr);

    // Create pipeline layout
    Bonsai::GraphicsPipelineLayoutDesc pipelineLayoutDesc{};
    pipelineLayoutDesc.descriptorSetLayoutCount = 0;
    pipelineLayoutDesc.descriptorSetLayouts = nullptr;
    pipelineLayoutDesc.pushConstantRangeCount = 0;
    pipelineLayoutDesc.pushConstantRanges = nullptr;

    auto pipelineLayout = _graphicsDevice->CreatePipelineLayout(pipelineLayoutDesc);
    ASSERT_NE(pipelineLayout, nullptr);

    // Set up vertex input
    constexpr Bonsai::GraphicsVertexBinding vertexBindings[] = {
        Bonsai::GraphicsVertexBinding{ 0, 3 * sizeof(float), Bonsai::GraphicsVertexInputRate_PerVertex },
    };
    constexpr Bonsai::GraphicsVertexAttribute vertexAttributes[] = {
        Bonsai::GraphicsVertexAttribute{ 0, 0, Bonsai::GraphicsFormat_RGB32_SFloat, 0 },
    };

    // Create render pipeline
    Bonsai::GraphicsRenderPipelineDesc renderPipelineDesc{};
    renderPipelineDesc.pipelineLayout = pipelineLayout;

    renderPipelineDesc.vertexShaderEntrypoint = "VSMain"_entrypoint;
    renderPipelineDesc.fragmentShaderEntrypoint = "PSMain"_entrypoint;
    renderPipelineDesc.vertexShaderBytecode = Bonsai::GraphicsShaderBytecode{ bytecode->getBufferPointer(), bytecode->getBufferSize() };
    renderPipelineDesc.fragmentShaderBytecode = Bonsai::GraphicsShaderBytecode{ bytecode->getBufferPointer(), bytecode->getBufferSize() };

    renderPipelineDesc.vertexInputState.vertexBindingCount = 1;
    renderPipelineDesc.vertexInputState.vertexBindings = vertexBindings;
    renderPipelineDesc.vertexInputState.vertexAttributeCount = 1;
    renderPipelineDesc.vertexInputState.vertexAttributes = vertexAttributes;

    renderPipelineDesc.primitiveTopology = Bonsai::GraphicsPrimitiveTopology_TriangleList;
    renderPipelineDesc.stripCutValue = Bonsai::GraphicsIndexBufferStripCutValue_None;

    renderPipelineDesc.rasterState.polygonMode = Bonsai::GraphicsPolygonMode_Fill;
    renderPipelineDesc.rasterState.cullMode = Bonsai::GraphicsCullMode_None;
    renderPipelineDesc.rasterState.frontCounterClockwise = false;
    renderPipelineDesc.rasterState.depthClampEnable = false;
    renderPipelineDesc.rasterState.depthBiasEnable = false;
    renderPipelineDesc.rasterState.depthBiasConstantFactor = 0.0F;
    renderPipelineDesc.rasterState.depthBiasClamp = 0.0F;
    renderPipelineDesc.rasterState.depthBiasSlopeFactor = 0.0F;

    renderPipelineDesc.multisampleState.sampleCount = 1;
    renderPipelineDesc.multisampleState.sampleMask = 0;
    renderPipelineDesc.multisampleState.alphaToCoverage = false;
    renderPipelineDesc.multisampleState.alphaToOne = false;

    renderPipelineDesc.depthStencilState.depthTest = true;
    renderPipelineDesc.depthStencilState.depthWrite = true;
    renderPipelineDesc.depthStencilState.depthCompareOp = Bonsai::GraphicsCompareOp_Less;
    renderPipelineDesc.depthStencilState.stencilTest = false;

    renderPipelineDesc.blendState.logicOp = Bonsai::GraphicsLogicOp_Undefined;
    renderPipelineDesc.blendState.renderTargets[0].blendEnable = false;
    renderPipelineDesc.blendState.renderTargets[0].colorWriteMask = Bonsai::GraphicsColorComponent_All;

    renderPipelineDesc.renderTargetCount = 1;
    renderPipelineDesc.renderTargetFormats[0] = Bonsai::GraphicsFormat_RGBA8_UNorm_SRGB;
    renderPipelineDesc.depthStencilFormat = Bonsai::GraphicsFormat_D24_UNorm_S8_UInt;

    auto renderPipeline = _graphicsDevice->CreateRenderPipeline(renderPipelineDesc);
    ASSERT_NE(renderPipeline, nullptr);

    _graphicsDevice->DestroyRenderPipeline(renderPipeline);
    _graphicsDevice->DestroyPipelineLayout(pipelineLayout);
}

TEST_F(GraphicsDeviceTests, TestCreateComputePipeline)
{
    // Compile test shader
    Slang::ComPtr<slang::IBlob> bytecode = _shaderCompiler->CompileShaderFromFile(Bonsai::Filesystem::GetResourcePath("resources/shaders/test_shader.slang"));
    ASSERT_NE(bytecode, nullptr);

    // Create pipeline layout
    Bonsai::GraphicsPipelineLayoutDesc pipelineLayoutDesc{};
    pipelineLayoutDesc.descriptorSetLayoutCount = 0;
    pipelineLayoutDesc.descriptorSetLayouts = nullptr;
    pipelineLayoutDesc.pushConstantRangeCount = 0;
    pipelineLayoutDesc.pushConstantRanges = nullptr;

    auto pipelineLayout = _graphicsDevice->CreatePipelineLayout(pipelineLayoutDesc);
    ASSERT_NE(pipelineLayout, nullptr);

    // Create compute pipeline
    Bonsai::GraphicsComputePipelineDesc computePipelineDesc{};
    computePipelineDesc.pipelineLayout = pipelineLayout;
    computePipelineDesc.computeShaderEntrypoint = "CSMain"_entrypoint;
    computePipelineDesc.computeShaderBytecode = Bonsai::GraphicsShaderBytecode{ bytecode->getBufferPointer(), bytecode->getBufferSize() };

    auto computePipeline = _graphicsDevice->CreateComputePipeline(computePipelineDesc);
    ASSERT_NE(computePipeline, nullptr);

    _graphicsDevice->DestroyComputePipeline(computePipeline);
    _graphicsDevice->DestroyPipelineLayout(pipelineLayout);
}

TEST_F(GraphicsDeviceTests, TestStartAndSubmitEmptyTransferBatch)
{
    Bonsai::TransferBatch* batch = _graphicsDevice->StartTransferBatch();
    
    // Do nothing...

    _graphicsDevice->SubmitTransferBatch(batch);
    _graphicsDevice->WaitForTransferBatch(batch);
}

TEST_F(GraphicsDeviceTests, TestStartAndSubmitSimpleTransferBatch)
{
    // Constants
    constexpr uint32_t BufferElementCount = 1024;
    constexpr uint32_t BufferSize = BufferElementCount * sizeof(uint32_t);

    // Create source buffer
    Bonsai::GraphicsBufferDesc bufferDesc{};
    bufferDesc.heapType = Bonsai::GraphicsHeapType_Upload; // Require host visibility
    bufferDesc.size = BufferSize;
    bufferDesc.usage = Bonsai::GraphicsBufferUsage_TransferSrc;
    auto* srcBuffer = _graphicsDevice->CreateBuffer(bufferDesc);

    // Create transfer buffer
    bufferDesc.heapType = Bonsai::GraphicsHeapType_ReadBack;
    bufferDesc.usage = Bonsai::GraphicsBufferUsage_TransferDst;
    auto* dstBuffer = _graphicsDevice->CreateBuffer(bufferDesc);

    // Set up src buffer contents
    uint32_t srcBufferData[BufferElementCount]{};
    for (size_t i = 0; i < BufferElementCount; i++) {
        srcBufferData[i] = static_cast<uint32_t>(i);
    }
    _graphicsDevice->CopyToBuffer(srcBuffer, srcBufferData, BufferSize, 0);

    // Verify buffers are valid
    ASSERT_NE(srcBuffer, nullptr);
    ASSERT_NE(dstBuffer, nullptr);

    // Start transfer batch
    Bonsai::TransferBatch* batch = _graphicsDevice->StartTransferBatch();

    // Record transfer commands
    Bonsai::GraphicsCommandBuffer* commandBuffer = _graphicsDevice->BeginCommandBuffer();
    ASSERT_NE(commandBuffer, nullptr);
    commandBuffer->CopyBufferToBuffer(srcBuffer, dstBuffer, BufferSize, 0, 0);
    _graphicsDevice->SubmitTransferCommands(batch, commandBuffer);

    // Submit transfer batch
    _graphicsDevice->SubmitTransferBatch(batch);
    _graphicsDevice->WaitForTransferBatch(batch);

    // Verify destination buffer contents
    uint32_t dstBufferData[BufferElementCount]{};
    _graphicsDevice->CopyFromBuffer(dstBuffer, dstBufferData, BufferSize, 0);
    for (size_t i = 0; i < BufferElementCount; i++) {
        ASSERT_EQ(srcBufferData[i], dstBufferData[i]);
    }

    // Cleanup
    _graphicsDevice->DestroyBuffer(srcBuffer);
    _graphicsDevice->DestroyBuffer(dstBuffer);
}
