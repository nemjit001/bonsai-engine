#pragma once
#ifndef BONSAI_TEXTURE_HPP
#define BONSAI_TEXTURE_HPP

#include <cstdint>
#include <vector>
#include <Core/Hash.hpp>
#include <Gfx/BonsaiGraphics.hpp>
#include "Assets/AssetType.hpp"

namespace Bonsai
{
    /// @brief Enumeration of available texture color spaces.
    enum class TextureColorSpace
    {
        Linear  = 0,
        sRGB    = 1,
    };

    /// @brief Configuration for texture sample operations.
    struct TextureSamplerConfig
    {
        bool operator==(TextureSamplerConfig const& rhs) const = default;
        bool operator!=(TextureSamplerConfig const& rhs) const = default;

        GraphicsFilter filterMode = GraphicsFilter_Linear;
        GraphicsSamplerMipmapMode mipmapMode = GraphicsSamplerMipmapMode_Linear;
        GraphicsSamplerAddressMode addressModeU = GraphicsSamplerAddressMode_Repeat;
        GraphicsSamplerAddressMode addressModeV = GraphicsSamplerAddressMode_Repeat;
        GraphicsSamplerAddressMode addressModeW = GraphicsSamplerAddressMode_Repeat;
    };

    /// @brief The Texture asset contains host-side texture data for rendering.
    class Texture : public IAssetType
    {
    public:
        Texture() = default;
        Texture(
            TextureColorSpace colorSpace,
            uint32_t width,
            uint32_t height,
            uint32_t components,
            uint32_t mipLevels,
            std::vector<uint8_t> const& data
        );

        /// @brief Get the texture width.
        /// @return 
        uint32_t GetWidth() const { return _width; }

        /// @brief Get the texture height.
        /// @return 
        uint32_t GetHeight() const { return _height; }

        /// @brief Get the number of color components in the texture in range [1, 4].
        /// @return 
        uint32_t GetComponents() const { return _components; }

        /// @brief Get the number of mip levels for the texture.
        /// @return 
        uint32_t GetMipLevels() const { return _mipLevels; }

        /// @brief Get the configured texture color space.
        /// @return 
        TextureColorSpace GetColorSpace() const { return _colorSpace; }

        /// @brief Set the texture color space.
        /// @param colorSpace 
        void SetColorSpace(TextureColorSpace colorSpace);

        /// @brief Get the texture sample configuration.
        /// @return 
        TextureSamplerConfig const& GetSamplerConfig() const { return _samplerConfig; }

        /// @brief Set the texture sample configuration.
        /// @param sampleConfig 
        void SetSamplerConfig(TextureSamplerConfig const& samplerConfig);

        /// @brief Get the texture data buffer.
        /// @return 
        uint8_t const* GetData() const { return _data.data(); }

    private:
        uint32_t _width = 0;
        uint32_t _height = 0;
        uint32_t _components = 0;
        uint32_t _mipLevels = 1;
        TextureColorSpace _colorSpace = TextureColorSpace::sRGB;
        TextureSamplerConfig _samplerConfig;
        std::vector<uint8_t> _data;
    };
} // namespace Bonsai

/// @brief Hash value for texture sampler config.
template<>
struct std::hash<Bonsai::TextureSamplerConfig>
{
    constexpr size_t operator()(Bonsai::TextureSamplerConfig const& val) const noexcept
    {
        size_t seed = 0;
        Bonsai::HashCombine(seed, val.filterMode);
        Bonsai::HashCombine(seed, val.mipmapMode);
        Bonsai::HashCombine(seed, val.addressModeU);
        Bonsai::HashCombine(seed, val.addressModeV);
        Bonsai::HashCombine(seed, val.addressModeW);
        return seed;
    }
};

#endif //BONSAI_TEXTURE_HPP
