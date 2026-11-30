#include "GraphicsCommandBufferImpl.hpp"

#include <algorithm>

namespace Bonsai
{
    GraphicsCommandBufferImpl::GraphicsCommandBufferImpl()
    {
        // Ensure to reserve at least enough space for the expected number of commands
        _trackedResources.reserve(ExpectedCommandsPerCommandBuffer); // 1 graphics resource per command? should be fine...
        _commands.reserve(ExpectedCommandsPerCommandBuffer);
    }

    void GraphicsCommandBufferImpl::Reset()
    {
        _trackedResources.clear();
        _commands.clear();
    }

    void GraphicsCommandBufferImpl::PipelineBarrier(
        GraphicsBarrier* globalBarriers,
        size_t globalBarrierCount,
        GraphicsBufferBarrier* bufferBarriers,
        size_t bufferBarrierCount,
        GraphicsTextureBarrier* textureBarriers,
        size_t textureBarrierCount
    )
    {
        // Ensure barrier counts don't exceed maximum
        globalBarrierCount = std::min(globalBarrierCount, static_cast<size_t>(Graphics::MaxGlobalBarriers));
        bufferBarrierCount = std::min(bufferBarrierCount, static_cast<size_t>(Graphics::MaxBufferBarriers));
        textureBarrierCount = std::min(textureBarrierCount, static_cast<size_t>(Graphics::MaxTextureBarriers));

        // Copy over barrier data
        std::array<GraphicsBarrier, Graphics::MaxGlobalBarriers> storedGlobalBarriers{};
        for (size_t i = 0; i < globalBarrierCount; i++) {
            storedGlobalBarriers[i] = globalBarriers[i];
        }

        std::array<GraphicsBufferBarrier, Graphics::MaxBufferBarriers> storedBufferBarriers{};
        for (size_t i = 0; i < bufferBarrierCount; i++) {
            storedBufferBarriers[i] = bufferBarriers[i];
        }

        std::array<GraphicsTextureBarrier, Graphics::MaxTextureBarriers> storedTextureBarriers{};
        for (size_t i = 0; i < textureBarrierCount; i++) {
            storedTextureBarriers[i] = textureBarriers[i];
        }

        // Set up command state
        GraphicsCommandPipelineBarrier commandPipelineBarrier{};
        commandPipelineBarrier.globalBarrierCount = globalBarrierCount;
        commandPipelineBarrier.bufferBarrierCount = bufferBarrierCount; 
        commandPipelineBarrier.textureBarrierCount = textureBarrierCount;
        commandPipelineBarrier.globalBarriers = storedGlobalBarriers;
        commandPipelineBarrier.bufferBarriers = storedBufferBarriers;
        commandPipelineBarrier.textureBarriers = storedTextureBarriers;       

        GraphicsCommand command{};
        command.type = GraphicsCommandType_PipelineBarrier;
        command.data.commandPipelineBarrier = commandPipelineBarrier;

        _commands.push_back(command);

        // Track barrier resources
        for (auto const& barrier : storedBufferBarriers) {
            TrackResource(barrier.buffer);
        }

        for (auto const& barrier : storedTextureBarriers) {
            TrackResource(barrier.texture);
        }
    }

    void GraphicsCommandBufferImpl::CopyBufferToBuffer(
        GraphicsBuffer* src,
        GraphicsBuffer* dst,
        size_t size,
        size_t srcOffset,
        size_t dstOffset
    )
    {
        GraphicsCommandCopyBufferToBuffer commandCopyBufferToBuffer{};
        commandCopyBufferToBuffer.src = src;
        commandCopyBufferToBuffer.dst = dst;
        commandCopyBufferToBuffer.size = size;
        commandCopyBufferToBuffer.srcOffset = srcOffset;
        commandCopyBufferToBuffer.dstOffset = dstOffset;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_CopyBufferToBuffer;
        command.data.commandCopyBufferToBuffer = commandCopyBufferToBuffer;

        _commands.push_back(command);
        TrackResource(src);
        TrackResource(dst);
    }

    void GraphicsCommandBufferImpl::CopyBufferToTexture(
        GraphicsBuffer* src,
        GraphicsTexture* dst,
        size_t bufferOffset,
        size_t bufferRowLength,
        size_t bufferImageHeight,
        GraphicsTextureSubresourceRange const& textureSubresource,
        Offset3D const& textureOffset,
        Extent3D const& textureExtent
    )
    {
        GraphicsCommandCopyBufferToTexture commandCopyBufferToTexture{};
        commandCopyBufferToTexture.src = src;
        commandCopyBufferToTexture.dst = dst;
        commandCopyBufferToTexture.bufferOffset = bufferOffset;
        commandCopyBufferToTexture.bufferRowLength = bufferRowLength;
        commandCopyBufferToTexture.bufferImageHeight = bufferImageHeight;
        commandCopyBufferToTexture.textureSubresource = textureSubresource;
        commandCopyBufferToTexture.textureOffset = textureOffset;
        commandCopyBufferToTexture.textureExtent = textureExtent;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_CopyBufferToTexture;
        command.data.commandCopyBufferToTexture = commandCopyBufferToTexture;

        _commands.push_back(command);
        TrackResource(src);
        TrackResource(dst);
    }

    void GraphicsCommandBufferImpl::CopyTextureToBuffer(
        GraphicsTexture* src,
        GraphicsBuffer* dst,
        size_t bufferOffset,
        size_t bufferRowLength,
        size_t bufferImageHeight,
        GraphicsTextureSubresourceRange const& textureSubresource,
        Offset3D const& textureOffset,
        Extent3D const& textureExtent
    )
    {
        GraphicsCommandCopyTextureToBuffer commandCopyTextureToBuffer{};
        commandCopyTextureToBuffer.src = src;
        commandCopyTextureToBuffer.dst = dst;
        commandCopyTextureToBuffer.bufferOffset = bufferOffset;
        commandCopyTextureToBuffer.bufferRowLength = bufferRowLength;
        commandCopyTextureToBuffer.bufferImageHeight = bufferImageHeight;
        commandCopyTextureToBuffer.textureSubresource = textureSubresource;
        commandCopyTextureToBuffer.textureOffset = textureOffset;
        commandCopyTextureToBuffer.textureExtent = textureExtent;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_CopyTextureToBuffer;
        command.data.commandCopyTextureToBuffer = commandCopyTextureToBuffer;

        _commands.push_back(command);
        TrackResource(src);
        TrackResource(dst);
    }

    void GraphicsCommandBufferImpl::CopyTextureToTexture(
        GraphicsTexture* src,
        GraphicsTexture* dst,
        Offset3D const& srcOffset,
        GraphicsTextureSubresourceRange const& srcSubresource,
        Offset3D const& dstOffset,
        GraphicsTextureSubresourceRange const& dstSubresource,
        Extent3D const& extent
    )
    {
        GraphicsCommandCopyTextureToTexture commandCopyTextureToTexture{};
        commandCopyTextureToTexture.src = src;
        commandCopyTextureToTexture.dst = dst;
        commandCopyTextureToTexture.srcOffset = srcOffset;
        commandCopyTextureToTexture.srcSubresource = srcSubresource;
        commandCopyTextureToTexture.dstOffset = dstOffset;
        commandCopyTextureToTexture.dstSubresource = dstSubresource;
        commandCopyTextureToTexture.extent = extent;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_CopyTextureToTexture;
        command.data.commandCopyTextureToTexture = commandCopyTextureToTexture;

        _commands.push_back(command);
        TrackResource(src);
        TrackResource(dst);
    }

    void GraphicsCommandBufferImpl::ClearRenderTarget(
        GraphicsTextureView* textureView,
        GraphicsClearColorValue const& clearValue
    )
    {
        GraphicsCommandClearRenderTarget commandClearRenderTarget{};
        commandClearRenderTarget.textureView = textureView;
        commandClearRenderTarget.clearValue = clearValue;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_ClearRenderTarget;
        command.data.commandClearRenderTarget = commandClearRenderTarget;

        _commands.push_back(command);
        TrackResource(textureView);
    }

    void GraphicsCommandBufferImpl::ClearDepthStencilTarget(
        GraphicsTextureView* textureView,
        GraphicsClearDepthStencilValue const& clearValue
    )
    {
        GraphicsCommandClearDepthStencilTarget commandClearDepthStencilTarget{};
        commandClearDepthStencilTarget.textureView = textureView;
        commandClearDepthStencilTarget.clearValue = clearValue;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_ClearDepthStencilTarget;
        command.data.commandClearDepthStencilTarget = commandClearDepthStencilTarget;

        _commands.push_back(command);
        TrackResource(textureView);
    }

    void GraphicsCommandBufferImpl::SetViewport(
        GraphicsViewport const& viewport
    )
    {
        GraphicsCommandSetViewport commandSetViewport{};
        commandSetViewport.viewport = viewport;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_SetViewport;
        command.data.commandSetViewport = commandSetViewport;

        _commands.push_back(command);
    }

    void GraphicsCommandBufferImpl::SetScissorRect(
        Rect2D const& scissorRect
    )
    {
        GraphicsCommandSetScissorRect commandSetScissorRect{};
        commandSetScissorRect.scissorRect = scissorRect;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_SetScissorRect;
        command.data.commandSetScissorRect = commandSetScissorRect;

        _commands.push_back(command);
    }

    void GraphicsCommandBufferImpl::SetLineWidth(
        float lineWidth
    )
    {
        GraphicsCommandSetLineWidth commandSetLineWidth{};
        commandSetLineWidth.lineWidth = lineWidth;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_SetLineWidth;
        command.data.commandSetLineWidth = commandSetLineWidth;

        _commands.push_back(command);
    }

    void GraphicsCommandBufferImpl::SetBlendConstants(
        float r,
        float g,
        float b,
        float a
    )
    {
        GraphicsCommandSetBlendConstants commandSetBlendConstants{};
        commandSetBlendConstants.blendConstants[0] = r;
        commandSetBlendConstants.blendConstants[1] = g;
        commandSetBlendConstants.blendConstants[2] = b;
        commandSetBlendConstants.blendConstants[3] = a;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_SetBlendConstants;
        command.data.commandSetBlendConstants = commandSetBlendConstants;

        _commands.push_back(command);
    }

    void GraphicsCommandBufferImpl::SetStencilReference(
        uint32_t stencilReference
    )
    {
        GraphicsCommandSetStencilReference commandSetStencilReference{};
        commandSetStencilReference.stencilReference = stencilReference;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_SetStencilReference;
        command.data.commandSetStencilReference = commandSetStencilReference;

        _commands.push_back(command);
    }

    void GraphicsCommandBufferImpl::BindRenderPipeline(
        GraphicsRenderPipeline* renderPipeline
    )
    {
        GraphicsCommandBindRenderPipeline commandBindRenderPipeline{};
        commandBindRenderPipeline.renderPipeline = renderPipeline;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_BindRenderPipeline;
        command.data.commandBindRenderPipeline = commandBindRenderPipeline;

        _commands.push_back(command);
        TrackResource(renderPipeline);
    }

    void GraphicsCommandBufferImpl::BindComputePipeline(
        GraphicsComputePipeline* computePipeline
    )
    {
        GraphicsCommandBindComputePipeline commandBindComputePipeline{};
        commandBindComputePipeline.computePipeline = computePipeline;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_BindComputePipeline;
        command.data.commandBindComputePipeline = commandBindComputePipeline;

        _commands.push_back(command);
        TrackResource(computePipeline);
    }

    void GraphicsCommandBufferImpl::PushConstants(
        GraphicsPipelineLayout* pipelineLayout,
        GraphicsShaderStageFlags stages,
        size_t offset,
        size_t size,
        void const* data
    )
    {
        // Ensure byte size does not exceed maximum
        size = std::min(size, static_cast<size_t>(Graphics::MaxPushConstantsSize));

        // Reinterpret data as byte buffer
        uint8_t const* bytes = reinterpret_cast<uint8_t const*>(data);
        std::array<uint8_t, Graphics::MaxPushConstantsSize> pushConstantData{};
        for (size_t i = 0; i < size; i++) {
            pushConstantData[i] = bytes[i];
        }

        // Set up command state
        GraphicsCommandPushConstants commandPushConstants{};
        commandPushConstants.pipelineLayout = pipelineLayout;
        commandPushConstants.stages = stages;
        commandPushConstants.offset = offset;
        commandPushConstants.size = size;
        commandPushConstants.data = pushConstantData;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_PushConstants;
        command.data.commandPushConstants = commandPushConstants;

        _commands.push_back(command);
        TrackResource(pipelineLayout);
    }

    void GraphicsCommandBufferImpl::BindRenderDescriptorSets(
        GraphicsPipelineLayout* pipelineLayout,
        size_t firstSet,
        GraphicsDescriptorSet* const* descriptorSets,
        size_t descriptorSetCount
    )
    {
        // Ensure bound descriptor set count does not exceed allowed maximum
        descriptorSetCount = std::min(descriptorSetCount, static_cast<size_t>(Graphics::MaxBoundDescriptorSets));

        // Copy over descriptor set data
        std::array<GraphicsDescriptorSet*, Graphics::MaxBoundDescriptorSets> boundDescriptorSets{};
        for (size_t i = 0; i < descriptorSetCount; i++) {
            boundDescriptorSets[i] = descriptorSets[i];
        }

        // Set up command state
        GraphicsCommandBindDescriptorSets commandBindDescriptorSets{};
        commandBindDescriptorSets.pipelineLayout = pipelineLayout;
        commandBindDescriptorSets.firstSet = firstSet;
        commandBindDescriptorSets.descriptorSetCount = descriptorSetCount;
        commandBindDescriptorSets.descriptorSets = boundDescriptorSets;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_BindRenderDescriptorSets;
        command.data.commandBindDescriptorSets = commandBindDescriptorSets;

        _commands.push_back(command);

        // Track resources
        TrackResource(pipelineLayout);
        for (auto const& descriptorSet : boundDescriptorSets) {
            TrackResource(descriptorSet);
        }
    }

    void GraphicsCommandBufferImpl::BindComputeDescriptorSets(
        GraphicsPipelineLayout* pipelineLayout,
        size_t firstSet,
        GraphicsDescriptorSet* const* descriptorSets,
        size_t descriptorSetCount
    )
    {
        // Ensure bound descriptor set count does not exceed allowed maximum
        descriptorSetCount = std::min(descriptorSetCount, static_cast<size_t>(Graphics::MaxBoundDescriptorSets));

        // Copy over descriptor set data
        std::array<GraphicsDescriptorSet*, Graphics::MaxBoundDescriptorSets> boundDescriptorSets{};
        for (size_t i = 0; i < descriptorSetCount; i++) {
            boundDescriptorSets[i] = descriptorSets[i];
        }

        // Set up command state
        GraphicsCommandBindDescriptorSets commandBindDescriptorSets{};
        commandBindDescriptorSets.pipelineLayout = pipelineLayout;
        commandBindDescriptorSets.firstSet = firstSet;
        commandBindDescriptorSets.descriptorSetCount = descriptorSetCount;
        commandBindDescriptorSets.descriptorSets = boundDescriptorSets;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_BindComputeDescriptorSets;
        command.data.commandBindDescriptorSets = commandBindDescriptorSets;

        _commands.push_back(command);

        // Track resources
        TrackResource(pipelineLayout);
        for (auto const& descriptorSet : boundDescriptorSets) {
            TrackResource(descriptorSet);
        }
    }

    void GraphicsCommandBufferImpl::BindVertexBuffers(
        size_t firstSlot,
        GraphicsBuffer* const* buffers,
        size_t bufferCount,
        size_t* offsets
    )
    {
        // Ensure vertex buffer count does not exceed allowed maximum
        bufferCount = std::min(bufferCount, static_cast<size_t>(Graphics::MaxVertexInputBindings));

        // Copy over binding data
        std::array<GraphicsBuffer*, Graphics::MaxVertexInputBindings> vertexBuffers{};
        std::array<size_t, Graphics::MaxVertexInputBindings> vertexOffsets{};
        for (size_t i = 0; i < bufferCount; i++)
        {
            vertexBuffers[i] = buffers[i];
            vertexOffsets[i] = offsets[i];
        }

        // Set up command state
        GraphicsCommandBindVertexBuffers commandBindVertexBuffers{};
        commandBindVertexBuffers.firsSlot = firstSlot;
        commandBindVertexBuffers.bufferCount = bufferCount;
        commandBindVertexBuffers.buffers = vertexBuffers;
        commandBindVertexBuffers.offsets = vertexOffsets;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_BindVertexBuffers;
        command.data.commandBindVertexBuffers = commandBindVertexBuffers;

        _commands.push_back(command);

        // Track vertex buffer resources
        for (auto const& buffer : vertexBuffers) {
            TrackResource(buffer);
        }
    }

    void GraphicsCommandBufferImpl::BindIndexBuffer(
        GraphicsBuffer* buffer,
        size_t offset,
        GraphicsIndexType indexType
    )
    {
        GraphicsCommandBindIndexBuffer commandBindIndexBuffer{};
        commandBindIndexBuffer.buffer = buffer;
        commandBindIndexBuffer.offset = offset;
        commandBindIndexBuffer.indexType = indexType;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_BindIndexBuffer;
        command.data.commandBindIndexBuffer = commandBindIndexBuffer;

        _commands.push_back(command);
        TrackResource(buffer);
    }

    void GraphicsCommandBufferImpl::Draw(
        uint32_t vertexCount,
        uint32_t instanceCount,
        uint32_t firstVertex,
        uint32_t firstInstance
    )
    {
        GraphicsCommandDraw commandDraw{};
        commandDraw.vertexCount = vertexCount;
        commandDraw.instanceCount = instanceCount;
        commandDraw.firstVertex = firstVertex;
        commandDraw.firstInstance = firstInstance;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_Draw;
        command.data.commandDraw = commandDraw;

        _commands.push_back(command);
    }

    void GraphicsCommandBufferImpl::DrawIndexed(
        uint32_t indexCount,
        uint32_t instanceCount,
        uint32_t firstIndex,
        int32_t vertexOffset,
        uint32_t firstInstance
    )
    {
        GraphicsCommandDrawIndexed commandDrawIndexed{};
        commandDrawIndexed.indexCount = indexCount;
        commandDrawIndexed.instanceCount = instanceCount;
        commandDrawIndexed.firstIndex = firstIndex;
        commandDrawIndexed.vertexOffset = vertexOffset;
        commandDrawIndexed.firstInstance = firstInstance;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_DrawIndexed;
        command.data.commandDrawIndexed = commandDrawIndexed;

        _commands.push_back(command);
    }

    void GraphicsCommandBufferImpl::DrawIndexedIndirect(
        GraphicsBuffer* buffer,
        size_t offset,
        uint32_t drawCount,
        uint32_t stride
    )
    {
        GraphicsCommandDrawIndexedIndirect commandDrawIndexedIndirect{};
        commandDrawIndexedIndirect.buffer = buffer;
        commandDrawIndexedIndirect.offset = offset;
        commandDrawIndexedIndirect.drawCount = drawCount;
        commandDrawIndexedIndirect.stride = stride;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_DrawIndexedIndirect;
        command.data.commandDrawIndexedIndirect = commandDrawIndexedIndirect;

        _commands.push_back(command);
        TrackResource(buffer);
    }

    void GraphicsCommandBufferImpl::Dispatch(
        uint32_t sizeX,
        uint32_t sizeY,
        uint32_t sizeZ
    )
    {
        GraphicsCommandDispatch commandDispatch{};
        commandDispatch.sizeX = sizeX;
        commandDispatch.sizeY = sizeY;
        commandDispatch.sizeZ = sizeZ;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_Dispatch;
        command.data.commandDispatch = commandDispatch;

        _commands.push_back(command);
    }

    void GraphicsCommandBufferImpl::DispatchIndirect(
        GraphicsBuffer* buffer,
        size_t offset
    )
    {
        GraphicsCommandDispatchIndirect commandDispatchIndirect{};
        commandDispatchIndirect.buffer = buffer;
        commandDispatchIndirect.offset = offset;

        GraphicsCommand command{};
        command.type = GraphicsCommandType_DispatchIndirect;
        command.data.commandDispatchIndirect = commandDispatchIndirect;

        _commands.push_back(command);
        TrackResource(buffer);
    }

    void GraphicsCommandBufferImpl::BeginRendering(
        Rect2D const& renderArea,
        GraphicsRenderAttachmentInfo* renderAttachments,
        size_t renderAttachmentCount,
        GraphicsRenderAttachmentInfo* depthStencilAttachment
    )
    {
        // Ensure render attachment count does not exceed allowed maximum
        renderAttachmentCount = std::min(renderAttachmentCount, static_cast<size_t>(Graphics::MaxRenderTargets));

        // Copy over render attachment data
        std::array<GraphicsRenderAttachmentInfo, Graphics::MaxRenderTargets> boundRenderAttachments{};
        for (size_t i = 0; i < renderAttachmentCount; i++) {
            boundRenderAttachments[i] = renderAttachments[i];
        }

        // Check for depth stencil attachment
        bool const hasDepthStencilAttachment = depthStencilAttachment != nullptr;

        // Set up command state
        GraphicsCommandBeginRendering commandBeginRendering{};
        commandBeginRendering.renderArea = renderArea;
        commandBeginRendering.renderAttachmentCount = renderAttachmentCount;
        commandBeginRendering.hasDepthStencilAttachment = hasDepthStencilAttachment;
        commandBeginRendering.renderAttachments = boundRenderAttachments;
        if (hasDepthStencilAttachment) {
            commandBeginRendering.depthStencilAttachment = *depthStencilAttachment;
        }

        GraphicsCommand command{};
        command.type = GraphicsCommandType_BeginRendering;
        command.data.commandBeginRendering = commandBeginRendering;

        _commands.push_back(command);

        // Track resources
        for (auto const& attachment : boundRenderAttachments)
        {
            TrackResource(attachment.renderTarget);
            TrackResource(attachment.resolveTarget);
        }

        if (hasDepthStencilAttachment)
        {
            TrackResource(depthStencilAttachment->renderTarget);
            TrackResource(depthStencilAttachment->resolveTarget);
        }
    }

    void GraphicsCommandBufferImpl::EndRendering()
    {
        GraphicsCommand command{};
        command.type = GraphicsCommandType_EndRendering;

        _commands.push_back(command);
    }

    void GraphicsCommandBufferImpl::TrackResource(GraphicsResource* resource)
    {
        if (resource == nullptr) {
            return;
        }

        resource->AddRef();
        _trackedResources.push_back(resource);
    }
} // namespace Bonsai
