#include "TextureLoader.hpp"

#define STB_IMAGE_IMPLEMENTATION

#include <cstring>
#include <Core/Logger.hpp>
#include <stb_image.h>

namespace Bonsai
{
    std::unique_ptr<TypeErasedAsset> TextureLoader::LoadTypeErased(
        [[maybe_unused]] AssetLoadContext const& loadContext,
        Filesystem::Path const& path,
        [[maybe_unused]] std::optional<std::string_view> const& subresource
    ) const
    {
        BONSAI_LOG_TRACE("Loading texture file: \"{}\"", path.string());

        // Read LDR image file
        int width = 0;
        int height = 0;
        int components = 0;
        std::string const pathString = path.string();
        stbi_uc* buffer = stbi_load(pathString.c_str(), &width, &height, &components, 0);
        if (!buffer)
        {
            BONSAI_LOG_ERROR("Could not load texture file \"{}\"", path.string());
            return {};
        }

        // Best guess color space based on components:)
        TextureColorSpace const colorSpace = components >= 3 ?
            TextureColorSpace::sRGB : TextureColorSpace::Linear;

        // Copy to owned storage
        std::vector<uint8_t> owned(width * height * components);
        std::memcpy(owned.data(), buffer, owned.size());
        stbi_image_free(buffer);

        // Create texture
        BONSAI_LOG_TRACE("Finished loading texture file");
        return std::make_unique<Texture>(
            static_cast<uint32_t>(width),
            static_cast<uint32_t>(height),
            static_cast<uint32_t>(components),
            1u,
            colorSpace,
            owned
        );
    }

    std::string_view const* TextureLoader::GetSupportedExtensions(size_t& outCount) const
    {
        outCount = SupportedExtensions.size();
        return SupportedExtensions.data();
    }
} // namespace Bonsai
