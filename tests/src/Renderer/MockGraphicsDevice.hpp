#pragma once
#ifndef BONSAI_TESTS_MOCK_GRAPHICS_DEVICE_HPP
#define BONSAI_TESTS_MOCK_GRAPHICS_DEVICE_HPP

#include <gmock/gmock.h>
#include "Gfx/BonsaiGraphics.hpp"

namespace Bonsai::Test
{
    /// @brief Mock graphics device for use in renderer tests.
    class MockGraphicsDevice : public Bonsai::GraphicsDevice
    {
    public:
        MOCK_METHOD(GraphicsHandle<GraphicsBuffer>, CreateBuffer, (GraphicsBufferDesc const& bufferDesc), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsTexture>, CreateTexture, (GraphicsTextureDesc const& textureDesc), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsTextureView>, CreateTextureView, (GraphicsTextureViewDesc const& textureViewDesc), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsTextureView>, CreateDefaultTextureView, (GraphicsTexture* texture), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsSampler>, CreateSampler, (GraphicsSamplerDesc const& samplerDesc), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsDescriptorSetLayout>, CreateDescriptorSetLayout, (GraphicsDescriptorSetLayoutDesc const& descriptorSetLayoutDesc), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsDescriptorSet>, CreateDescriptorSet, (FrameContext* frameContext, GraphicsDescriptorSetDesc const& descriptorSetDesc), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsPipelineLayout>, CreatePipelineLayout, (GraphicsPipelineLayoutDesc const& pipelineLayoutDesc), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsRenderPipeline>, CreateRenderPipeline, (GraphicsRenderPipelineDesc const& renderPipelineDesc), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsComputePipeline>, CreateComputePipeline, (GraphicsComputePipelineDesc const& computePipelineDesc), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsSwapchain>, CreateSwapchain, (GraphicsSwapchainDesc const& swapchainDesc), (override));
        MOCK_METHOD(void, CopyToBuffer, (GraphicsBuffer* buffer, void const* data, size_t size, size_t offset), (override));
        MOCK_METHOD(void, CopyFromBuffer, (GraphicsBuffer* buffer, void* outData, size_t size, size_t offset), (override));
        MOCK_METHOD(GraphicsCommandBuffer*, BeginCommandBuffer, (), (override));
        MOCK_METHOD(FrameId, GetFrameId, (FrameContext* frameContext), (const override));
        MOCK_METHOD(FrameContext*, StartFrame, (GraphicsSwapchain** swapchains, size_t swapchainCount), (override));
        MOCK_METHOD(void, SubmitFrameCommands, (FrameContext* frameContext, GraphicsCommandBuffer* commandBuffer), (override));
        MOCK_METHOD(void, SubmitFrame, (FrameContext* frameContext), (override));
        MOCK_METHOD(TransferBatch*, StartTransferBatch, (), (override));
        MOCK_METHOD(void, SubmitTransferCommands, (TransferBatch* transferBatch, GraphicsCommandBuffer* commandBuffer), (override));
        MOCK_METHOD(void, SubmitTransferBatch, (TransferBatch* transferBatch), (override));
        MOCK_METHOD(void, WaitForTransferBatch, (TransferBatch* transferBatch), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsTexture>, GetSwapchainBackbuffer, (GraphicsSwapchain* swapchain), (override));
        MOCK_METHOD(GraphicsHandle<GraphicsTextureView>, GetSwapchainBackbufferView, (GraphicsSwapchain* swapchain), (override));
        MOCK_METHOD(GraphicsFormat, GetSwapchainFormat, (GraphicsSwapchain* swapchain), (override));
        MOCK_METHOD(Extent2D, GetSwapchainExtent, (GraphicsSwapchain* swapchain), (override));
        MOCK_METHOD(void, ResizeSwapchain, (GraphicsSwapchain* swapchain, uint32_t width, uint32_t height), (override));
        MOCK_METHOD(void, WaitForIdle, (), (override));
    };
} //namespace Bonsai::Test

#endif //BONSAI_TESTS_MOCK_GRAPHICS_DEVICE_HPP
