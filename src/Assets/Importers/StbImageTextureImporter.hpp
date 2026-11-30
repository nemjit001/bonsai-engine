#pragma once
#ifndef BONSAI_STB_IMAGE_TEXTURE_IMPORTER_HPP
#define BONSAI_STB_IMAGE_TEXTURE_IMPORTER_HPP

#include <memory>
#include <Core/Filesystem.hpp>

namespace Bonsai
{
    class Texture;

    /// @brief Texture importer. Imports texture assets using STB image.
    class StbImageTextureImporter
    {
    public:
        /// @brief Import a texture using STB image.
        /// @param path Path to the asset to import.
        /// @return The imported Bonsai texture.
        static std::shared_ptr<Texture> Import(Filesystem::Path const& path);
    };
} // namespace Bonsai

#endif //BONSAI_STB_IMAGE_TEXTURE_IMPORTER_HPP
