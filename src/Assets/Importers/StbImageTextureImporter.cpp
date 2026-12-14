#include "StbImageTextureImporter.hpp"

#define STB_IMAGE_IMPLEMENTATION

#include <stb_image.h>
#include <Core/Logger.hpp>
#include "Assets/Texture.hpp"

namespace Bonsai
{
    std::shared_ptr<Texture> StbImageTextureImporter::Import(Filesystem::Path const& path)
    {
        // Load LDR image using stb image
        int width = 0;
        int height = 0;
        int components = 0;
        std::string const pathString = path.string();
        stbi_uc* buffer = stbi_load(pathString.c_str(), &width, &height, &components, 0);
        if (buffer == nullptr)
        {
            SPDLOG_ERROR("Failed to load image file: {}", pathString);
            return nullptr;
        }

        // Determine color space based on components (less than 3 components is probably non-color data)
        // Color space can be updated on textures after import.
        TextureColorSpace const colorSpace = components < 3 ? TextureColorSpace::Linear : TextureColorSpace::sRGB;

        // Calculate max mip levels for texture
        uint32_t const xMips = std::log2(width) + 1;
        uint32_t const yMips = std::log2(height) + 1;
        uint32_t const mipLevels = std::min(xMips, yMips);

        // Copy image data to owned buffer
        size_t const bufferSize = width * height * components;
        std::vector<uint8_t> data(buffer, buffer + bufferSize);
        stbi_image_free(buffer);

        SPDLOG_TRACE("Imported texture (width: {} | height: {} | components: {} | mip levels: {})", width, height, components, mipLevels);
        return std::make_unique<Texture>(colorSpace, width, height, components, mipLevels, data);
    }
} // namespace Bonsai
