#include "GraphicsDeviceImpl.hpp"

#include <cstring>
#include "Gfx/Internal/GraphicsTypesInternal.hpp"

namespace Bonsai
{
    GraphicsDeviceImpl::GraphicsDeviceImpl()
        :
        _commandBufferPool(std::make_unique<GraphicsCommandBufferPool>())
    {
        //
    }

    GraphicsHandle<GraphicsTextureView> GraphicsDeviceImpl::CreateDefaultTextureView(GraphicsTexture* texture)
    {
        if (texture == nullptr) {
            return nullptr;
        }

        GraphicsTextureDesc const& textureDesc = texture->GetDesc();

        GraphicsTextureSubresourceRange subresourceRange{};
        subresourceRange.aspectMask = GraphicsHelpers::GetGraphicsTextureAspectFlags(textureDesc.textureFormat);
        subresourceRange.baseMipLevel = 0;
        subresourceRange.levelCount = Graphics::RemainingMipLevels;
        subresourceRange.baseArrayLayer = 0;
        subresourceRange.layerCount = Graphics::RemainingArrayLayers;

        GraphicsTextureViewDesc textureViewDesc{};
        textureViewDesc.texture = texture;
        textureViewDesc.viewFormat = textureDesc.textureFormat;
        textureViewDesc.viewType = GraphicsHelpers::GetGraphicsTextureViewType(textureDesc.textureType, textureDesc.depthOrLayers);
        textureViewDesc.subresourceRange = subresourceRange;

        return CreateTextureView(textureViewDesc);
    }

    void GraphicsDeviceImpl::CopyToBuffer(GraphicsBuffer* buffer, void const* data, size_t size, size_t offset)
    {
        // Get mapped buffer pointer
        void* bufferData = buffer->GetMappedMemory();
        if (bufferData == nullptr) {
            return;
        }

        // Copy data to buffer
        bufferData = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(bufferData) + offset);
        std::memcpy(bufferData, data, size);
    }

    void GraphicsDeviceImpl::CopyFromBuffer(GraphicsBuffer* buffer, void* outData, size_t size, size_t offset)
    {
        // Check output pointer
        if (outData == nullptr) {
            return;
        }

        // Get mapped buffer pointer
        void* bufferData = buffer->GetMappedMemory();
        if (bufferData == nullptr) {
            return;
        }

        // Copy data from buffer
        bufferData = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(bufferData) + offset);
        std::memcpy(outData, bufferData, size);
    }

    GraphicsCommandBuffer* GraphicsDeviceImpl::BeginCommandBuffer()
    {
        return _commandBufferPool->BeginNewCommandBuffer();
    }
    
    FrameId GraphicsDeviceImpl::GetFrameId(FrameContext* frameContext) const
    {
        if (frameContext == nullptr) {
            return 0;
        }

        return frameContext->frameId;
    }

    void GraphicsDeviceImpl::SubmitFrameCommands(FrameContext* frameContext, GraphicsCommandBuffer* commandBuffer)
    {
        if (frameContext == nullptr) {
            return;
        }

        frameContext->commandBuffers.push_back(commandBuffer);
    }

    void GraphicsDeviceImpl::SubmitTransferCommands(TransferBatch* transferBatch, GraphicsCommandBuffer* commandBuffer)
    {
        if (transferBatch == nullptr) {
            return;
        }

        transferBatch->commandBuffers.push_back(commandBuffer);
    }

    GraphicsHandle<GraphicsTexture> GraphicsDeviceImpl::GetSwapchainBackbuffer(GraphicsSwapchain* swapchain)
    {
        if (swapchain == nullptr) {
            return nullptr;
        }

        // Return the backbuffer texture
        GraphicsHandle<GraphicsTexture> backbuffer(swapchain->GetBackbuffer());
        backbuffer->AddRef();
        return backbuffer;
    }

    GraphicsHandle<GraphicsTextureView> GraphicsDeviceImpl::GetSwapchainBackbufferView(GraphicsSwapchain* swapchain)
    {
        if (swapchain == nullptr) {
            return nullptr;
        }

        // Return the backbuffer view
        GraphicsHandle<GraphicsTextureView> backbufferView(swapchain->GetBackbufferView());
        backbufferView->AddRef();
        return backbufferView;
    }

    GraphicsFormat GraphicsDeviceImpl::GetSwapchainFormat(GraphicsSwapchain* swapchain)
    {
        if (swapchain == nullptr) {
            return GraphicsFormat_Unknown;
        }

        return swapchain->GetFormat();
    }

    Extent2D GraphicsDeviceImpl::GetSwapchainExtent(GraphicsSwapchain* swapchain)
    {
        if (swapchain == nullptr) {
            return { 0, 0 };
        }

        return swapchain->GetExtent();
    }
} // namespace Bonsai
