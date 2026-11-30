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
        TextureColorSpace colorSpace,
        uint32_t width,
        uint32_t height,
        uint32_t components,
        uint32_t mipLevels,
        std::vector<uint8_t> const& data
    )
        :
        _width(width),
        _height(height),
        _components(components),
        _mipLevels(mipLevels),
        _colorSpace(colorSpace),
        _sampleConfig(),
        _data(data)
    {
        //
    }

    void Texture::SetColorSpace(TextureColorSpace colorSpace)
    {
        _colorSpace = colorSpace;
    }

    void Texture::SetSampleConfig(TextureSampleConfig const& sampleConfig)
    {
        _sampleConfig = sampleConfig;
    }
} // namespace Bonsai
