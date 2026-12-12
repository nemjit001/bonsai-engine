#pragma once
#ifndef BONSAI_TEXTURE_CACHE_HPP
#define BONSAI_TEXTURE_CACHE_HPP

#include <cstdint>
#include <optional>
#include <unordered_map>
#include <vector>
#include <Gfx/BonsaiGraphics.hpp>
#include "Assets/AssetHandle.hpp"
#include "Assets/Texture.hpp"
#include "Renderer/UploadPool.hpp"

namespace Bonsai
{
    using SamplerId = uint32_t;
    using TextureId = uint32_t;

    /// @brief Invalid sampler id, used to mark invalid samplers.
    static constexpr TextureId INVALID_SAMPLER_ID = ~0;
    /// @brief Invalid texture id, used to mark invalid textures.
    static constexpr TextureId INVALID_TEXTURE_ID = ~0;

    /// @brief Render representation of Bonsai sampler state for textures.
    struct RenderSamplerState
    {
        GraphicsHandle<GraphicsSampler> sampler;
    };

    /// @brief Render representation of Bonsai textures.
    struct RenderTexture
    {
        SamplerId samplerId;
        GraphicsHandle<GraphicsTexture> texture;
        GraphicsHandle<GraphicsTextureView> view;
    };

    /// @brief The TextureCache maintains a shader heap for samplers and sampled textures ready for reading in shaders.
    class TextureCache
    {
    private:
        explicit TextureCache(GraphicsDevice* graphicsDevice);

    public:
        /// @brief Create a texture cache.
        /// @param graphicsDevice Graphics device to use in the texture cache.
        /// @return The texture cache.
        static std::optional<TextureCache> Create(GraphicsDevice* graphicsDevice);

        /// @brief Add a texture to the texture cache. This will associate a sampler with a texture.
        /// @param texture Texture to add.
        /// @return The assigned texture id.
        TextureId AddTexture(AssetHandle<Texture> const& texture);

        /// @brief Remove a texture from the texture cache.
        /// @param texture Texture to remove.
        void RemoveTexture(AssetHandle<Texture> const& texture);

        /// @brief Upload texture data using an upload pool.
        /// @param uploadPool Upload pool to use for texture data upload.
        /// @param commandBuffer Command buffer to use for transfer commands.
        void UploadTextureData(UploadPool& uploadPool, GraphicsCommandBuffer* commandBuffer);

        /// @brief Get the host-side sampler heap.
        /// @param count Number of samplers in the sampler heap.
        /// @return The data pointer to the start of the sampler heap.
        RenderSamplerState const* GetSamplerHeap(size_t& count) const;

        /// @brief Get the host-side texture heap.
        /// @param count The number of textures in the texture heap.
        /// @return The data pointer to the start of the texture heap.
        RenderTexture const* GetTextureHeap(size_t& count) const;

        /// @brief Clear the texture cache.
        void Clear();

    private:
        /// @brief Allocate a sampler in the sampler heap.
        /// @return The sampler id.
        SamplerId AllocateSampler();

        /// @brief Allocate a texture in the texture heap.
        /// @return The texture heap.
        TextureId AllocateTexture();

        /// @brief Free a sampler in the sampler heap.
        /// @param samplerId Sampler id to free.
        void FreeSampler(SamplerId const& samplerId);

        /// @brief Free a texture in the texture heap.
        /// @param textureId Texture id to free.
        void FreeTexture(TextureId const& textureId);
        
        /// @brief Add a sampler config to the texture cache.
        /// @param samplerConfig Sampler config to add.
        /// @return The assigned sampler id.
        SamplerId AddSamplerConfig(TextureSamplerConfig const& samplerConfig);

        /// @brief Remove a sampler config from the texture cache.
        /// @param samplerConfig Sampler config to remove.
        void RemoveSamplerConfig(TextureSamplerConfig const& samplerConfig);

        /// @brief Determine a suitable texture format for a texture asset.
        /// @param texture The texture to determine a format for.
        /// @return The determined graphics format.
        GraphicsFormat DetermineTextureFormat(Texture const& texture) const;

    private:
        GraphicsDevice* _graphicsDevice = nullptr;

        std::unordered_map<TextureSamplerConfig, SamplerId> _samplerCache;
        std::unordered_map<AssetHandle<Texture>, TextureId> _textureCache;
        std::vector<SamplerId> _samplerFreeList;
        std::vector<TextureId> _textureFreeList;

        std::vector<uint32_t> _samplerRefCounts;
        std::vector<uint32_t> _textureRefCounts;
        std::vector<RenderSamplerState> _samplerHeap;
        std::vector<RenderTexture> _textureHeap;
    };
} // namespace Bonsai

#endif //BONSAI_TEXTURE_CACHE_HPP
