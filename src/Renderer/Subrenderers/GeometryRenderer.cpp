#include "GeometryRenderer.hpp"

#include <Core/Logger.hpp>
#include "Assets/Mesh.hpp"
#include "Renderer/RenderManager.hpp"
#include "Renderer/RenderWorld.hpp"
#include "Renderer/ShaderTypes.hpp"

namespace Bonsai
{
    bool GeometryRenderer::Initialize(RenderManager* renderManager, ShaderCompiler* shaderCompiler)
    {
        SPDLOG_TRACE("Creating geometry renderer pipelines");
        _renderManager = renderManager;
        assert(_renderManager != nullptr);

        // Get graphics device
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();

        // Create bindless descriptor set layout
        // FIXME(nemjit001): Determine sane upper bound for bindless descriptor sizes (query device?)
        GraphicsDescriptorSetLayoutBinding bindlessDescriptorBindings[] = {
            GraphicsDescriptorSetLayoutBinding{ 0, GraphicsDescriptorType_Sampler, 4096, GraphicsShaderStage_Vertex | GraphicsShaderStage_Fragment , nullptr },
            GraphicsDescriptorSetLayoutBinding{ 1, GraphicsDescriptorType_SampledImage, 4096, GraphicsShaderStage_Vertex | GraphicsShaderStage_Fragment , nullptr },
        };

        GraphicsDescriptorSetLayoutDesc bindlessDescriptorSetLayoutDesc{};
        bindlessDescriptorSetLayoutDesc.bindingCount = std::size(bindlessDescriptorBindings);
        bindlessDescriptorSetLayoutDesc.bindings = bindlessDescriptorBindings;

        _bindlessDescriptorSetLayout = graphicsDevice->CreateDescriptorSetLayout(bindlessDescriptorSetLayoutDesc);
        if (_bindlessDescriptorSetLayout == nullptr) {
            return false;
        }

        // Create scene data descriptor set layout
        GraphicsDescriptorSetLayoutBinding sceneDataDescriptorBindings[] = {
            GraphicsDescriptorSetLayoutBinding{ 0, GraphicsDescriptorType_StorageBuffer, 1, GraphicsShaderStage_Vertex | GraphicsShaderStage_Fragment , nullptr },
            GraphicsDescriptorSetLayoutBinding{ 1, GraphicsDescriptorType_StorageBuffer, 1, GraphicsShaderStage_Vertex | GraphicsShaderStage_Fragment , nullptr },
            GraphicsDescriptorSetLayoutBinding{ 2, GraphicsDescriptorType_StorageBuffer, 1, GraphicsShaderStage_Vertex | GraphicsShaderStage_Fragment , nullptr },
            GraphicsDescriptorSetLayoutBinding{ 3, GraphicsDescriptorType_StorageBuffer, 1, GraphicsShaderStage_Vertex | GraphicsShaderStage_Fragment , nullptr },
            GraphicsDescriptorSetLayoutBinding{ 4, GraphicsDescriptorType_StorageBuffer, 1, GraphicsShaderStage_Vertex | GraphicsShaderStage_Fragment , nullptr },
            GraphicsDescriptorSetLayoutBinding{ 5, GraphicsDescriptorType_StorageBuffer, 1, GraphicsShaderStage_Vertex | GraphicsShaderStage_Fragment , nullptr },
        };

        GraphicsDescriptorSetLayoutDesc sceneDataDescriptorSetLayoutDesc{};
        sceneDataDescriptorSetLayoutDesc.bindingCount = std::size(sceneDataDescriptorBindings);
        sceneDataDescriptorSetLayoutDesc.bindings = sceneDataDescriptorBindings;

        _sceneDataDescriptorSetLayout = graphicsDevice->CreateDescriptorSetLayout(sceneDataDescriptorSetLayoutDesc);
        if (_sceneDataDescriptorSetLayout == nullptr) {
            return false;
        }

        // Set up render pipeline layout
        GraphicsPushConstantRange pushConstantRanges[] = {
            GraphicsPushConstantRange{ GraphicsShaderStage_Vertex | GraphicsShaderStage_Fragment, 0, sizeof(Shader::DrawParams) },
        };

        GraphicsDescriptorSetLayout* setLayouts[] = { _bindlessDescriptorSetLayout.Get(), _sceneDataDescriptorSetLayout.Get() };
        GraphicsPipelineLayoutDesc renderPipelineLayoutDesc{};
        renderPipelineLayoutDesc.descriptorSetLayoutCount = std::size(setLayouts);
        renderPipelineLayoutDesc.descriptorSetLayouts = setLayouts;
        renderPipelineLayoutDesc.pushConstantRangeCount = std::size(pushConstantRanges);
        renderPipelineLayoutDesc.pushConstantRanges = pushConstantRanges;

        _renderPipelineLayout = graphicsDevice->CreatePipelineLayout(renderPipelineLayoutDesc);
        if (_renderPipelineLayout == nullptr) {
            return false;
        }

        // Compile unlit pipeline shader
        Slang::ComPtr<slang::IBlob> const unlitShader = shaderCompiler->CompileShaderFromFile(Filesystem::GetResourcePath("resources/shaders/unlit.slang"));
        if (unlitShader == nullptr) {
            return false;
        }

        // Set up vertex input state
        GraphicsVertexBinding vertexBindings[] = {
            GraphicsVertexBinding{ 0, sizeof(Vertex), GraphicsVertexInputRate_PerVertex },
        };

        GraphicsVertexAttribute vertexAttributes[] = {
            GraphicsVertexAttribute{ 0, 0, GraphicsFormat_RGB32_SFloat, offsetof(Vertex, position) },
            GraphicsVertexAttribute{ 1, 0, GraphicsFormat_RGB32_SFloat, offsetof(Vertex, normal) },
            GraphicsVertexAttribute{ 2, 0, GraphicsFormat_RGB32_SFloat, offsetof(Vertex, tangent) },
            GraphicsVertexAttribute{ 3, 0, GraphicsFormat_RG32_SFloat, offsetof(Vertex, texCoords) },
        };

        // Create unlit render pipeline
        GraphicsRenderPipelineDesc unlitPipelineDesc{};
        unlitPipelineDesc.pipelineLayout = _renderPipelineLayout.Get();
        unlitPipelineDesc.vertexShaderEntrypoint = "VSUnlitMain"_entrypoint;
        unlitPipelineDesc.fragmentShaderEntrypoint = "PSUnlitMain"_entrypoint;
        unlitPipelineDesc.vertexShaderBytecode = GraphicsShaderBytecode{ unlitShader->getBufferPointer(), unlitShader->getBufferSize() };
        unlitPipelineDesc.fragmentShaderBytecode = GraphicsShaderBytecode{ unlitShader->getBufferPointer(), unlitShader->getBufferSize() };
        unlitPipelineDesc.vertexInputState.vertexBindingCount = std::size(vertexBindings);
        unlitPipelineDesc.vertexInputState.vertexBindings = vertexBindings;
        unlitPipelineDesc.vertexInputState.vertexAttributeCount = std::size(vertexAttributes);
        unlitPipelineDesc.vertexInputState.vertexAttributes = vertexAttributes;
        unlitPipelineDesc.primitiveTopology = GraphicsPrimitiveTopology_TriangleList;
        unlitPipelineDesc.stripCutValue = GraphicsIndexBufferStripCutValue_None;
        unlitPipelineDesc.rasterState.polygonMode = GraphicsPolygonMode_Fill;
        unlitPipelineDesc.rasterState.cullMode = GraphicsCullMode_None;
        unlitPipelineDesc.rasterState.frontCounterClockwise = false;
        unlitPipelineDesc.multisampleState.sampleCount = 1;
        unlitPipelineDesc.depthStencilState.depthTest = true;
        unlitPipelineDesc.depthStencilState.depthWrite = true;
        unlitPipelineDesc.depthStencilState.depthCompareOp = GraphicsCompareOp_Less;
        unlitPipelineDesc.blendState.renderTargets[0].blendEnable = false;
        unlitPipelineDesc.blendState.renderTargets[0].colorWriteMask = GraphicsColorComponent_All;
        unlitPipelineDesc.renderTargetCount = 1;
        unlitPipelineDesc.renderTargetFormats[0] = GraphicsFormat_RGBA16_SFloat;
        unlitPipelineDesc.depthStencilFormat = GraphicsFormat_D24_UNorm_S8_UInt;

        _unlitRenderPipeline = graphicsDevice->CreateRenderPipeline(unlitPipelineDesc);
        if (_unlitRenderPipeline == nullptr) {
            return false;
        }

        return true;
    }

    void GeometryRenderer::Shutdown()
    {
        _unlitRenderPipeline.Reset();
        _renderPipelineLayout.Reset();
        _sceneDataDescriptorSetLayout.Reset();
        _bindlessDescriptorSetLayout.Reset();
    }

    void GeometryRenderer::PrepareRender(FrameContext* frameContext, RenderWorld const& renderWorld)
    {
        // Get graphics device
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();

        // Create bindless descriptor set
        {
            // Set up sampler bindings
            size_t const samplerHeapSize = renderWorld.samplers.size();
            std::vector<GraphicsDescriptorImageInfo> samplerDescriptorInfos(samplerHeapSize);
            for (size_t i = 0; i < samplerHeapSize; i++)
            {
                GraphicsHandle<GraphicsSampler> const sampler = renderWorld.samplers[i];

                GraphicsDescriptorImageInfo samplerDescriptorInfo{};
                samplerDescriptorInfo.sampler = sampler.Get();
                samplerDescriptorInfo.textureLayout = GraphicsTextureLayout_Undefined;
                samplerDescriptorInfo.textureView = nullptr;

                samplerDescriptorInfos[i] = samplerDescriptorInfo;
            }

            // Set up texture bindings
            size_t const textureHeapSize = renderWorld.textures.size();
            std::vector<GraphicsDescriptorImageInfo> textureDescriptorInfos(textureHeapSize);
            for (size_t i = 0; i < textureHeapSize; i++)
            {
                GraphicsHandle<GraphicsTextureView> const textureView = renderWorld.textures[i].view;

                GraphicsDescriptorImageInfo textureDescriptorInfo{};
                textureDescriptorInfo.sampler = nullptr;
                textureDescriptorInfo.textureLayout = GraphicsTextureLayout_ShaderReadOnly;
                textureDescriptorInfo.textureView = textureView.Get();

                textureDescriptorInfos[i] = textureDescriptorInfo;
            }

            if (samplerHeapSize > 0 && textureHeapSize > 0)
            {
                // Create bindless descriptor set with heap data
                GraphicsDescriptorSetBinding sceneDescriptorSetBindings[] = {
                    GraphicsDescriptorSetBinding{ 0, 0, static_cast<uint32_t>(samplerHeapSize), GraphicsDescriptorType_Sampler, nullptr, samplerDescriptorInfos.data() },
                    GraphicsDescriptorSetBinding{ 1, 0, static_cast<uint32_t>(textureHeapSize), GraphicsDescriptorType_SampledImage, nullptr, textureDescriptorInfos.data() },
                };

                GraphicsDescriptorSetDesc bindlessDescriptorSetDesc{};
                bindlessDescriptorSetDesc.descriptorSetLayout = _bindlessDescriptorSetLayout.Get();
                bindlessDescriptorSetDesc.bindingCount = std::size(sceneDescriptorSetBindings);
                bindlessDescriptorSetDesc.bindings = sceneDescriptorSetBindings;

                _bindlessDescriptorSet = graphicsDevice->CreateDescriptorSet(frameContext, bindlessDescriptorSetDesc);
                if (_bindlessDescriptorSet == nullptr) {
                    SPDLOG_WARN("Failed to create bindless descriptor set");
                }
            }
            else
            {
                // Create empty dummy empty descriptor set
                GraphicsDescriptorSetDesc bindlessDescriptorSetDesc{};
                bindlessDescriptorSetDesc.descriptorSetLayout = _bindlessDescriptorSetLayout.Get();
                bindlessDescriptorSetDesc.bindingCount = 0;
                bindlessDescriptorSetDesc.bindings = nullptr;

                _bindlessDescriptorSet = graphicsDevice->CreateDescriptorSet(frameContext, bindlessDescriptorSetDesc);
                if (_bindlessDescriptorSet == nullptr) {
                    SPDLOG_WARN("Failed to create dummy empty bindless descriptor set");
                }
            }
        }

        // Create scene descriptor set
        {
            GraphicsDescriptorBufferInfo meshBufferInfo{};
            meshBufferInfo.buffer = renderWorld.meshBuffer.buffer.Get();
            meshBufferInfo.offset = 0;
            meshBufferInfo.range = renderWorld.meshBuffer.size;

            GraphicsDescriptorBufferInfo subMeshBufferInfo{};
            subMeshBufferInfo.buffer = renderWorld.subMeshBuffer.buffer.Get();
            subMeshBufferInfo.offset = 0;
            subMeshBufferInfo.range = renderWorld.subMeshBuffer.size;

            GraphicsDescriptorBufferInfo materialBufferInfo{};
            materialBufferInfo.buffer = renderWorld.materialBuffer.buffer.Get();
            materialBufferInfo.offset = 0;
            materialBufferInfo.range = renderWorld.materialBuffer.size;
            
            GraphicsDescriptorBufferInfo cameraBufferInfo{};
            cameraBufferInfo.buffer = renderWorld.cameraBuffer.buffer.Get();
            cameraBufferInfo.offset = 0;
            cameraBufferInfo.range = renderWorld.cameraBuffer.size;

            GraphicsDescriptorBufferInfo renderObjectBufferInfo{};
            renderObjectBufferInfo.buffer = renderWorld.renderObjectBuffer.buffer.Get();
            renderObjectBufferInfo.offset = 0;
            renderObjectBufferInfo.range =  renderWorld.renderObjectBuffer.size;

            GraphicsDescriptorSetBinding sceneDescriptorSetBindings[] = {
                GraphicsDescriptorSetBinding{ 0, 0, 1, GraphicsDescriptorType_StorageBuffer, &meshBufferInfo, nullptr },
                GraphicsDescriptorSetBinding{ 1, 0, 1, GraphicsDescriptorType_StorageBuffer, &subMeshBufferInfo, nullptr },
                GraphicsDescriptorSetBinding{ 2, 0, 1, GraphicsDescriptorType_StorageBuffer, &materialBufferInfo, nullptr },
                GraphicsDescriptorSetBinding{ 3, 0, 1, GraphicsDescriptorType_StorageBuffer, &cameraBufferInfo, nullptr },
                GraphicsDescriptorSetBinding{ 4, 0, 1, GraphicsDescriptorType_StorageBuffer, &renderObjectBufferInfo, nullptr },
            };

            GraphicsDescriptorSetDesc sceneDescriptorSetDesc{};
            sceneDescriptorSetDesc.descriptorSetLayout = _sceneDataDescriptorSetLayout.Get();
            sceneDescriptorSetDesc.bindingCount = std::size(sceneDescriptorSetBindings);
            sceneDescriptorSetDesc.bindings = sceneDescriptorSetBindings;

            _sceneDataDescriptorSet = graphicsDevice->CreateDescriptorSet(frameContext, sceneDescriptorSetDesc);
            if (_sceneDataDescriptorSet == nullptr) {
                SPDLOG_WARN("Failed to create scene descriptor set");
            }
        }
    }

    void GeometryRenderer::Render(FrameContext* frameContext, Extent2D const& renderExtent, RenderWorld const& renderWorld)
    {
        // Get graphics device and render targets
        GraphicsDevice* graphicsDevice = _renderManager->GetGraphicsDevice();
        RenderTarget const& colorTarget = _renderManager->GetColorTarget();
        RenderTarget const& depthStencilTarget = _renderManager->GetDepthStencilTarget();

        // Get command buffer
        GraphicsCommandBuffer* commandBuffer = graphicsDevice->BeginCommandBuffer();

        // Prepare render targets for write
        {
            GraphicsTextureBarrier colorTargetWriteBarrier{};
            colorTargetWriteBarrier.texture = colorTarget.target.Get();
            colorTargetWriteBarrier.srcLayout = GraphicsTextureLayout_Undefined;
            colorTargetWriteBarrier.srcResourceState = GraphicsResourceState_RenderTarget_Read;
            colorTargetWriteBarrier.dstLayout = GraphicsTextureLayout_RenderTarget;
            colorTargetWriteBarrier.dstResourceState = GraphicsResourceState_RenderTarget_Write;
            colorTargetWriteBarrier.subresource.aspectMask = GraphicsTextureAspect_Color;
            colorTargetWriteBarrier.subresource.baseMipLevel = 0;
            colorTargetWriteBarrier.subresource.levelCount = 1;
            colorTargetWriteBarrier.subresource.baseArrayLayer = 0;
            colorTargetWriteBarrier.subresource.layerCount = 1;

            GraphicsTextureBarrier depthStencilTargetWriteBarrier{};
            depthStencilTargetWriteBarrier.texture = depthStencilTarget.target.Get();
            depthStencilTargetWriteBarrier.srcLayout = GraphicsTextureLayout_Undefined;
            depthStencilTargetWriteBarrier.srcResourceState = GraphicsResourceState_DepthStencilTarget_Read;
            depthStencilTargetWriteBarrier.dstLayout = GraphicsTextureLayout_DepthStencilTarget;
            depthStencilTargetWriteBarrier.dstResourceState = GraphicsResourceState_DepthStencilTarget_Write;
            depthStencilTargetWriteBarrier.subresource.aspectMask = GraphicsTextureAspect_Depth | GraphicsTextureAspect_Stencil;
            depthStencilTargetWriteBarrier.subresource.baseMipLevel = 0;
            depthStencilTargetWriteBarrier.subresource.levelCount = 1;
            depthStencilTargetWriteBarrier.subresource.baseArrayLayer = 0;
            depthStencilTargetWriteBarrier.subresource.layerCount = 1;

            GraphicsTextureBarrier renderAttachmentBarriers[] = { colorTargetWriteBarrier, depthStencilTargetWriteBarrier };
            commandBuffer->PipelineBarrier(nullptr, 0, nullptr, 0, renderAttachmentBarriers, std::size(renderAttachmentBarriers));
        }

        // Unlit render pass
        {
            // Begin render pass
            GraphicsRenderAttachmentInfo colorAttachmentInfo{};
            colorAttachmentInfo.renderTarget = colorTarget.targetView.Get();
            colorAttachmentInfo.loadOp = GraphicsLoadOp_Clear;
            colorAttachmentInfo.storeOp = GraphicsStoreOp_Store;
            colorAttachmentInfo.clearValue.color = GraphicsClearColorValue{{ 0.25F, 0.25F, 0.25F, 0.25F }};

            GraphicsRenderAttachmentInfo depthStencilAttachmentInfo{};
            depthStencilAttachmentInfo.renderTarget = depthStencilTarget.targetView.Get();
            depthStencilAttachmentInfo.loadOp = GraphicsLoadOp_Clear;
            depthStencilAttachmentInfo.storeOp = GraphicsStoreOp_DontCare;
            depthStencilAttachmentInfo.clearValue.depthStencil = GraphicsClearDepthStencilValue{ 1.0F, 0u };

            Rect2D renderArea{};
            renderArea.offset = Offset2D{ 0, 0 };
            renderArea.extent = renderExtent;

            commandBuffer->BeginRendering(renderArea, &colorAttachmentInfo, 1, &depthStencilAttachmentInfo);

            // Set viewport and scissor
            GraphicsViewport viewport{};
            viewport.x = 0.0F;
            viewport.y = 0.0F;
            viewport.width = static_cast<float>(renderExtent.width);
            viewport.height = static_cast<float>(renderExtent.height);
            viewport.minDepth = 0.0F;
            viewport.maxDepth = 1.0F;
            
            Rect2D scissorRect{};
            scissorRect.offset = Offset2D{ 0, 0 };
            scissorRect.extent = renderExtent;

            commandBuffer->SetViewport(viewport);
            commandBuffer->SetScissorRect(scissorRect);

            // Bind pipeline state
            commandBuffer->BindRenderPipeline(_unlitRenderPipeline.Get());

            GraphicsDescriptorSet* descriptorSets[] = { _bindlessDescriptorSet.Get(), _sceneDataDescriptorSet.Get() };
            commandBuffer->BindRenderDescriptorSets(_renderPipelineLayout.Get(), 0, descriptorSets, 2);

            // Record draw commands
            uint32_t lastObjectId = UINT32_MAX;
            for (auto const& drawCommand : renderWorld.geometryRenderQueue)
            {
                // Get draw params
                uint32_t const cameraId = drawCommand.sortKey.fields.cameraId;
                uint32_t const objectId = drawCommand.sortKey.fields.objectId;
                uint32_t const meshId = drawCommand.sortKey.fields.meshId;
                uint32_t const subMeshId = drawCommand.sortKey.fields.subMeshId;

                // Validate render mesh
                if (drawCommand.renderMesh.vertexBuffer == nullptr || drawCommand.renderMesh.indexBuffer == nullptr)
                {
                    SPDLOG_WARN("Invalid render mesh encountered for draw {}:{}:{}:{}", cameraId, objectId, meshId, subMeshId);
                    continue;
                }

                // Bind new render mesh buffers when object changes
                if (objectId != lastObjectId)
                {
                    size_t offsets[] = { 0 };
                    commandBuffer->BindVertexBuffers(0, &drawCommand.renderMesh.vertexBuffer, 1, offsets);
                    commandBuffer->BindIndexBuffer(drawCommand.renderMesh.indexBuffer.Get(), 0, GraphicsIndexType_UInt32);

                    lastObjectId = objectId;
                }

                // Push draw params
                Shader::DrawParams drawParams{};
                drawParams.cameraId = cameraId;
                drawParams.objectId = objectId;
                drawParams.meshId = meshId;
                drawParams.subMeshId = subMeshId;

                commandBuffer->PushConstants(_renderPipelineLayout.Get(), GraphicsShaderStage_Vertex | GraphicsShaderStage_Fragment, 0, sizeof(drawParams), &drawParams);

                // Draw submesh
                commandBuffer->DrawIndexed(drawCommand.subMesh.indexCount, 1, drawCommand.subMesh.indexOffset, 0, 0);
            }

            // End render pass
            commandBuffer->EndRendering();
        }

        // Submit commands
        graphicsDevice->SubmitFrameCommands(frameContext, commandBuffer);
    }

    void GeometryRenderer::PostRender()
    {
        _sceneDataDescriptorSet.Reset();
        _bindlessDescriptorSet.Reset();
    }
} // namespace Bonsai
