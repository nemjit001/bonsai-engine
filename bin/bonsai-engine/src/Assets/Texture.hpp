#pragma once
#ifndef BONSAI_TEXTURE_HPP
#define BONSAI_TEXTURE_HPP

#include <cstdint>
#include <vector>
#include "Asset.hpp"

namespace Bonsai
{
    /// @brief Available texture color spaces.
    enum class TextureColorSpace
    {
        Linear  = 0,
        sRGB    = 1,
    };

    /// @brief The Texture class represents a host-side Bonsai texture asset.
    class Texture final : public Asset<Texture>
    {
    public:
        Texture(
            uint32_t width,
            uint32_t height,
            uint32_t components,
            uint32_t mipLevels,
            TextureColorSpace colorSpace,
            std::vector<uint8_t> const& data
        );

        /// @brief Get the texture width in pixels.
        /// @return The texture width.
        uint32_t GetWidth() const;

        /// @brief Get the texture height in pixels.
        /// @return The texture height.
        uint32_t GetHeight() const;

        /// @brief Get the number of color components in the texture.
        /// @return The number of color components.
        uint32_t GetComponents() const;

        /// @brief Get the stored mip level count.
        /// @return The number of stored mip levels.
        uint32_t GetMipLevels() const;

        /// @brief Get the number of supported mip levels for the texture.
        /// @return The number of supported mip levels.
        uint32_t GetSupportedMipLevels() const;
        
        /// @brief Get the color space for the texture.
        /// @return The texture color space.
        TextureColorSpace GetColorSpace() const;

        /// @brief Set the color space for the texture.
        /// @param colorSpace The new texture color space.
        void SetColorSpace(TextureColorSpace const& colorSpace);

        /// @brief Get the texture data buffer.
        /// @param outDataSize Size of the texture data buffer.
        /// @return A pointer to the texture data.
        uint8_t const* GetData(size_t& outDataSize) const;

    private:
        uint32_t _width = 0;
        uint32_t _height = 0;
        uint32_t _components = 0;
        uint32_t _mipLevels = 0;
        TextureColorSpace _colorSpace = TextureColorSpace::Linear;
        std::vector<uint8_t> _data;
    };
} // namespace Bonsai

#endif //BONSAI_TEXTURE_HPP
