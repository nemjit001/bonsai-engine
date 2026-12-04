#pragma once
#ifndef BONSAI_TEXTURE_HPP
#define BONSAI_TEXTURE_HPP

#include <cstdint>
#include <vector>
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
    struct TextureSampleConfig
    {
        GraphicsFilter filterMode = GraphicsFilter_Linear;
        GraphicsSamplerMipmapMode mipmapMode = GraphicsSamplerMipmapMode_Linear;
        GraphicsSamplerAddressMode addressModeU = GraphicsSamplerAddressMode_Repeat;
        GraphicsSamplerAddressMode addressModeV = GraphicsSamplerAddressMode_Repeat;
        GraphicsSamplerAddressMode addressModeW = GraphicsSamplerAddressMode_Repeat;
        float lodBias = 0.0F;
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
        TextureSampleConfig const& GetSampleConfig() const { return _sampleConfig; }

        /// @brief Set the texture sample configuration.
        /// @param sampleConfig 
        void SetSampleConfig(TextureSampleConfig const& sampleConfig);

        /// @brief Get the texture data buffer.
        /// @return 
        uint8_t const* GetData() const { return _data.data(); }

    private:
        uint32_t _width = 0;
        uint32_t _height = 0;
        uint32_t _components = 0;
        uint32_t _mipLevels = 1;
        TextureColorSpace _colorSpace = TextureColorSpace::sRGB;
        TextureSampleConfig _sampleConfig;
        std::vector<uint8_t> _data;
    };
} // namespace Bonsai

#endif //BONSAI_TEXTURE_HPP
