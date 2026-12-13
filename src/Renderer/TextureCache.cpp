#include "TextureCache.hpp"

#include <Core/Logger.hpp>

namespace Bonsai
{
    TextureCache::TextureCache(GraphicsDevice* graphicsDevice)
        :
        _graphicsDevice(graphicsDevice)
    {
        //
    }

    std::optional<TextureCache> TextureCache::Create(GraphicsDevice* graphicsDevice)
    {
        if (graphicsDevice == nullptr) {
            return {};
        }

        return TextureCache(graphicsDevice);
    }

    SamplerId TextureCache::AddSamplerConfig(TextureSamplerConfig const& samplerConfig)
    {
        // Determine if sampler already exists
        auto const iter = _samplerCache.find(samplerConfig);
        if (iter != _samplerCache.end())
        {
            SamplerId const samplerId = iter->second;
            _samplerRefCounts[samplerId] += 1;
            return samplerId;
        }

        // Create sampler
        GraphicsSamplerDesc samplerDesc{};
        samplerDesc.magFilter = samplerConfig.filterMode;
        samplerDesc.minFilter = samplerConfig.filterMode;
        samplerDesc.mipmapMode = samplerConfig.mipmapMode;
        samplerDesc.addressModeU = samplerConfig.addressModeU;
        samplerDesc.addressModeV = samplerConfig.addressModeV;
        samplerDesc.addressModeW = samplerConfig.addressModeW;
        samplerDesc.compareOp = GraphicsCompareOp_Undefined;
        samplerDesc.maxAnisotropy = 0; // FIXME(nemjit001): Set this based on engine wide config (or disabled if marked in texture?) Same for mipLodBias and lod clamp
        samplerDesc.mipLodBias = 0.0F;
        samplerDesc.minLod = 0.0F;
        samplerDesc.maxLod = Graphics::LODClampNone;
        samplerDesc.borderColor = GraphicsBorderColor_TransparentBlack_Float;

        GraphicsHandle<GraphicsSampler> sampler = _graphicsDevice->CreateSampler(samplerDesc);
        if (!sampler)
        {
            SPDLOG_WARN("Failed to create sampler state!");
            return INVALID_SAMPLER_ID;
        }

        // Allocate sampler in heap
        SamplerId const samplerId = AllocateSampler();
        RenderSamplerState& samplerState = _samplerHeap[samplerId];
        samplerState.sampler = sampler;

        // Store sampler in cache
        _samplerCache.insert({ samplerConfig, samplerId });
        return samplerId;
    }

    void TextureCache::RemoveSamplerConfig(TextureSamplerConfig const& samplerConfig)
    {
        auto const iter = _samplerCache.find(samplerConfig);
        if (iter == _samplerCache.end()) {
            return;
        }

        SamplerId const samplerId = iter->second;
        if (_samplerRefCounts[samplerId] == 0)
        {
            SPDLOG_WARN("Attempting to free sampler {} with refcount of 0!", samplerId);
            return;
        }

        _samplerRefCounts[samplerId] -= 1;
        if (_samplerRefCounts[samplerId] == 0)
        {
            FreeSampler(samplerId);
            _samplerCache.erase(iter);
        }
    }

    TextureId TextureCache::AddTexture(AssetHandle<Texture> const& texture)
    {
        if (!texture.IsValid()) {
            return INVALID_TEXTURE_ID;
        }

        // Determine if texture already exists
        auto const iter = _textureCache.find(texture);
        if (iter != _textureCache.end())
        {
            TextureId const textureId = iter->second;
            _textureRefCounts[textureId] += 1;
            return textureId;
        }
        
        // Get texture asset
        auto const textureAsset = texture.Get();

        // Create texture and view
        GraphicsTextureDesc textureDesc{};
        textureDesc.heapType = GraphicsHeapType_Default;
        textureDesc.textureType = GraphicsTextureType_2D;
        textureDesc.textureFormat = DetermineTextureFormat(*textureAsset);
        textureDesc.width = textureAsset->GetWidth();
        textureDesc.height = textureAsset->GetHeight();
        textureDesc.depthOrLayers = 1;
        textureDesc.mipLevels = textureAsset->GetMipLevels();
        textureDesc.sampleCount = 1;
        textureDesc.tilingMode = GraphicsTextureTiling_Optimal;
        textureDesc.usage = GraphicsTextureUsage_SampledImage | GraphicsTextureUsage_TransferDst;

        GraphicsHandle<GraphicsTexture> newTexture = _graphicsDevice->CreateTexture(textureDesc);
        GraphicsHandle<GraphicsTextureView> newTextureView = _graphicsDevice->CreateDefaultTextureView(newTexture.Get());
        if (!newTexture || !newTextureView) {
            return INVALID_TEXTURE_ID;
        }

        // Allocate texture in heap
        TextureId const textureId = AllocateTexture();
        RenderTexture& renderTexture = _textureHeap[textureId];
        renderTexture.texture = newTexture;
        renderTexture.view = newTextureView;

        // Store texture in cache
        _textureCache.insert({ texture, textureId });
        return textureId;
    }

    void TextureCache::RemoveTexture(AssetHandle<Texture> const& texture)
    {
        auto const iter = _textureCache.find(texture);
        if (iter == _textureCache.end()) {
            return;
        }

        TextureId const textureId = iter->second;
        if (_textureRefCounts[textureId] == 0)
        {
            SPDLOG_WARN("Attempting to free texture {} with refcount of 0!", textureId);
            return;
        }

        _textureRefCounts[textureId] -= 1;
        if (_textureRefCounts[textureId] == 0)
        {
            FreeTexture(textureId);
            _textureCache.erase(iter);
        }
    }

    void TextureCache::UploadTextureData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer)
    {
        for (auto const& [ textureHandle, textureId ] : _textureCache)
        {
            // Skip non-dirty textures
            if (!_textureDirtyFlags[textureId]) {
                continue;
            }

            // Get texture data
            auto const texture = textureHandle.Get();
            RenderTexture const& renderTexture = _textureHeap[textureId];
            size_t const bufferRowLength = texture->GetWidth() * texture->GetComponents();
            size_t const bufferImageHeight = texture->GetHeight();

            // Set up subresource range for upload
            GraphicsTextureSubresourceRange subresource{};
            subresource.aspectMask = GraphicsTextureAspect_Color;
            subresource.baseMipLevel = 0;
            subresource.levelCount = 1;
            subresource.baseArrayLayer = 0;
            subresource.layerCount = 1;

            // Transition texture to transfer destination layout
            GraphicsTextureBarrier textureUploadBarrier{};
            textureUploadBarrier.srcResourceState = GraphicsResourceState_Transfer_Read;
            textureUploadBarrier.dstResourceState = GraphicsResourceState_Transfer_Write;
            textureUploadBarrier.srcLayout = GraphicsTextureLayout_Undefined;
            textureUploadBarrier.dstLayout = GraphicsTextureLayout_TransferDst;
            textureUploadBarrier.texture = renderTexture.texture.Get();
            textureUploadBarrier.subresource = subresource;
            commandBuffer->PipelineBarrier(nullptr, 0, nullptr, 0, &textureUploadBarrier, 1);

            // Upload texture data to first mip level
            bool const uploadSuccess = uploadPool.UploadToTexture(
                commandBuffer,
                renderTexture.texture.Get(),
                texture->GetData(),
                bufferRowLength,
                bufferImageHeight,
                subresource,
                Offset3D{ 0, 0, 0 },
                Extent3D{ texture->GetWidth(), texture->GetHeight(), 1 }
            );
            if (!uploadSuccess)
            {
                SPDLOG_WARN("Could not upload texture data for texture {} this frame!", textureId);
                break;
            }
            
            // Transition texture to shader read-only layout
            // TODO(nemjit001): Do online mipmap generation AFTER this resource upload has finished (batch on function?) -> requires way to mark render texture as requiring mipmap generation
            GraphicsTextureBarrier textureShaderReadBarrier{};
            textureShaderReadBarrier.srcResourceState = GraphicsResourceState_Transfer_Write;
            textureShaderReadBarrier.dstResourceState = GraphicsResourceState_PixelShader_Read;
            textureShaderReadBarrier.srcLayout = GraphicsTextureLayout_TransferDst;
            textureShaderReadBarrier.dstLayout = GraphicsTextureLayout_ShaderReadOnly;
            textureShaderReadBarrier.texture = renderTexture.texture.Get();
            textureShaderReadBarrier.subresource = subresource;
            commandBuffer->PipelineBarrier(nullptr, 0, nullptr, 0, &textureShaderReadBarrier, 1);

            // Mark texture as no longer dirty
            _textureDirtyFlags[textureId] = false;
        }
    }

    RenderSamplerState const* TextureCache::GetSamplerHeap(size_t& count) const
    {
        count = _samplerHeap.size();
        return _samplerHeap.data();
    }

    RenderTexture const* TextureCache::GetTextureHeap(size_t& count) const
    {
        count = _textureHeap.size();
        return _textureHeap.data();
    }

    void TextureCache::Clear()
    {
        _samplerCache.clear();
        _textureCache.clear();
        _samplerFreeList.clear();
        _textureFreeList.clear();
        _samplerRefCounts.clear();
        _textureRefCounts.clear();
        _samplerHeap.clear();
        _textureHeap.clear();
    }

    SamplerId TextureCache::AllocateSampler()
    {
        if (!_samplerFreeList.empty())
        {
            SamplerId const samplerId = _samplerFreeList.back();
            _samplerFreeList.pop_back();
            _samplerRefCounts[samplerId] = 1;
            return samplerId;
        }

        SamplerId const samplerId = static_cast<SamplerId>(_samplerHeap.size());
        _samplerRefCounts.emplace_back(1);
        _samplerHeap.emplace_back();
        return samplerId;
    }

    TextureId TextureCache::AllocateTexture()
    {
        if (!_textureFreeList.empty())
        {
            TextureId const textureId = _textureFreeList.back();
            _textureFreeList.pop_back();
            _textureRefCounts[textureId] = 1;
            _textureDirtyFlags[textureId] = true;
            return textureId;
        }

        TextureId const textureId = static_cast<TextureId>(_textureHeap.size());
        _textureRefCounts.emplace_back(1);
        _textureHeap.emplace_back();
        _textureDirtyFlags.emplace_back(true);
        return textureId;
    }

    void TextureCache::FreeSampler(SamplerId const& samplerId)
    {
        if (samplerId >= _samplerHeap.size()) {
            return;
        }

        
        RenderSamplerState& samplerState = _samplerHeap[samplerId];
        samplerState.sampler.Reset();

        _samplerFreeList.push_back(samplerId);
    }

    void TextureCache::FreeTexture(TextureId const& textureId)
    {
        if (textureId >= _textureHeap.size()) {
            return;
        }

        RenderTexture& texture = _textureHeap[textureId];
        texture.texture.Reset();
        texture.view.Reset();

        _textureFreeList.push_back(textureId);
    }

    GraphicsFormat TextureCache::DetermineTextureFormat(Texture const& texture) const
    {
        switch (texture.GetColorSpace())
        {
        case TextureColorSpace::Linear: {
            switch (texture.GetComponents())
            {
            case 1: return GraphicsFormat_R8_UNorm;
            case 2: return GraphicsFormat_RG8_UNorm;
            case 3: return GraphicsFormat_RGBA8_UNorm; // RGB8 textures are not supported on all backends
            case 4: return GraphicsFormat_RGBA8_UNorm;
            default:
                SPDLOG_WARN("Could not determine linear texture format for texture with {} components", texture.GetComponents());
                break;
            }
        } break;
        case TextureColorSpace::sRGB: {
            switch (texture.GetComponents())
            {
            case 3: return GraphicsFormat_RGBA8_UNorm_SRGB; // RGB8 textures are not supported on all backends
            case 4: return GraphicsFormat_RGBA8_UNorm_SRGB;
            default:
                SPDLOG_WARN("Could not determine sRGB texture format for texture with {} components", texture.GetComponents());
                break;
            }
        } break;
        }

        return GraphicsFormat_Unknown;
    }
} // namespace Bonsai

