#include "Texture.hpp"

#include <cmath>

namespace Bonsai
{
    Texture::Texture(
        uint32_t width,
        uint32_t height,
        uint32_t components,
        uint32_t mipLevels,
        TextureColorSpace colorSpace,
        std::vector<uint8_t> const& data
    )
        :
        _width(width),
        _height(height),
        _components(components),
        _mipLevels(mipLevels),
        _colorSpace(colorSpace),
        _data(data)
    {
        //
    }

    uint32_t Texture::GetWidth() const
    {
        return _width;
    }

    uint32_t Texture::GetHeight() const
    {
        return _height;
    }

    uint32_t Texture::GetComponents() const
    {
        return _components;
    }

    uint32_t Texture::GetMipLevels() const
    {
        return _mipLevels;
    }

    uint32_t Texture::GetSupportedMipLevels() const
    {
        return std::log2(std::min(_width, _height)) + 1;
    }
    
    TextureColorSpace Texture::GetColorSpace() const
    {
        return _colorSpace;
    }

    void Texture::SetColorSpace(TextureColorSpace const& colorSpace)
    {
        _colorSpace = colorSpace;
    }

    uint8_t const* Texture::GetData(size_t& outDataSize) const
    {
        outDataSize = _data.size();
        return _data.data();
    }
} // namespace Bonsai
