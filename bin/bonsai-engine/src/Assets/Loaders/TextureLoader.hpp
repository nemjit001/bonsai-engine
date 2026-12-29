#pragma once
#ifndef BONSAI_TEXTURE_LOADER_HPP
#define BONSAI_TEXTURE_LOADER_HPP

#include <array>
#include "Assets/AssetManager.hpp"
#include "Assets/Texture.hpp"

namespace Bonsai
{
    using namespace std::literals;

    /// @brief The TexureLoader implements image loading for LDR images.
    class TextureLoader : public AssetLoader<Texture>
    {
    public:
        std::unique_ptr<TypeErasedAsset> LoadTypeErased(
            AssetLoadContext const& loadContext,
            Filesystem::Path const& path,
            std::optional<std::string_view> const& subresource
        ) const override final;

        std::string_view const* GetSupportedExtensions(size_t& outCount) const override final;
        
    private:
        static constexpr std::array SupportedExtensions = {
            ".bmp"sv,
            ".tga"sv,
            ".jpg"sv,
            ".jpeg"sv,
            ".png"sv,
        };
    }; 
} // namespace Bonsai

#endif //BONSAI_TEXTURE_LOADER_HPP
