#include "Texture.hpp"

#include "Assets/AssetImporter.hpp"
#include "Assets/Importers/StbImageTextureImporter.hpp"

namespace Bonsai
{
    template<>
    std::shared_ptr<Texture> AssetImporter<Texture>::Import([[maybe_unused]] AssetManager& assetManager, Filesystem::Path const& path)
    {
        Filesystem::Path const extension = path.extension();
        if (extension == ".jpg"
            || extension == ".jpeg"
            || extension == ".png"
            || extension == ".tga"
            || extension == ".bmp"
        ) {
            return StbImageTextureImporter::Import(path);
        }

        return {};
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
        _samplerConfig(),
        _data(data)
    {
        //
    }

    void Texture::SetColorSpace(TextureColorSpace colorSpace)
    {
        _colorSpace = colorSpace;
    }

    void Texture::SetSamplerConfig(TextureSamplerConfig const& samplerConfig)
    {
        _samplerConfig = samplerConfig;
    }
} // namespace Bonsai
