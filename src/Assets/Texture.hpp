#pragma once
#ifndef BONSAI_TEXTURE_HPP
#define BONSAI_TEXTURE_HPP

#include <cstdint>
#include <vector>
#include "Assets/AssetType.hpp"

namespace Bonsai
{
    /// @brief The Texture asset contains host-side texture data for rendering.
    class Texture : public IAssetType
    {
    public:
        Texture() = default;
        Texture(
            uint32_t width,
            uint32_t height,
            uint32_t components,
            std::vector<uint8_t> const& data
        );

    private:
        uint32_t _width = 0;
        uint32_t _height = 0;
        uint32_t _components = 0;
        std::vector<uint8_t> _data;
    };
} // namespace Bonsai

#endif //BONSAI_TEXTURE_HPP
