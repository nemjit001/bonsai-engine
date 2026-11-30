#include "Texture.hpp"

#include "Assets/AssetImporter.hpp"
#include "Assets/Importers/StbImageTextureImporter.hpp"

namespace Bonsai
{
    template<>
    std::shared_ptr<Texture> AssetImporter<Texture>::Import([[maybe_unused]] AssetManager& assetManager, Filesystem::Path const& path)
    {
        return StbImageTextureImporter::Import(path);
    }

    Texture::Texture(
        uint32_t width,
        uint32_t height,
        uint32_t components,
        std::vector<uint8_t> const& data
    )
        :
        _width(width),
        _height(height),
        _components(components),
        _data(data)
    {
        //
    }
} // namespace Bonsai
