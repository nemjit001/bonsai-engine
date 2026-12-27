#pragma once
#ifndef BONSAI_TEXTURE_HPP
#define BONSAI_TEXTURE_HPP

#include <cstdint>
#include <vector>
#include "Asset.hpp"

namespace Bonsai
{
    enum class TextureColorSpace
    {
        Linear  = 0,
        sRGB    = 1,
    };

    class Texture : public Asset<Texture>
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

        uint32_t GetWidth() const;

        uint32_t GetHeight() const;

        uint32_t GetComponents() const;

        uint32_t GetMipLevels() const;

        uint32_t GetSupportedMipLevels() const;
        
        TextureColorSpace GetColorSpace() const;

        void SetColorSpace(TextureColorSpace const& colorSpace);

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
