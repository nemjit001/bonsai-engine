#include "AssetManager.hpp"

#include <Core/Logger.hpp>
#include "Assets/Loaders/TextureLoader.hpp"
#include "Assets/Loaders/WavefrontMeshLoader.hpp"
#include "Assets/Loaders/WavefrontModelLoader.hpp"

namespace Bonsai
{
    AssetManager::AssetManager()
    {
        //
    }

    AssetManager::~AssetManager()
    {
        BONSAI_LOG_TRACE("Shutting down AssetManager");
    }

    std::unique_ptr<AssetManager> AssetManager::Create()
    {
        BONSAI_LOG_TRACE("Initializing AssetManager");
        auto assetManager = std::unique_ptr<AssetManager>(new AssetManager());

        // Register default asset loaders
        assetManager->RegisterLoader<Mesh>(std::make_unique<WavefrontMeshLoader>());
        assetManager->RegisterLoader<Model>(std::make_unique<WavefrontModelLoader>());
        assetManager->RegisterLoader<Texture>(std::make_unique<TextureLoader>());

        BONSAI_LOG_TRACE("Initialized AssetManager");
        return assetManager;
    }
    
    TypeErasedAssetLoader const* AssetManager::GetLoaderByTypeIdAndExtension(TypeId const& typeId, std::string_view const& extension) const
    {
        // Check if a loader exists for this type id
        if (!_loaders.contains(typeId)) {
            return {};
        }

        // Get the registered loader
        auto const* loader = _loaders.at(typeId).get();

        // Check if the registered loader supports the file extension
        size_t supportedExtensionCount = 0;
        auto const* supportedExtensions = loader->GetSupportedExtensions(supportedExtensionCount);
        std::vector<std::string_view> const extensions(supportedExtensions, supportedExtensions + supportedExtensionCount);
        auto const iter = std::find_if(extensions.begin(), extensions.end(), [&extension](std::string_view const& supported) {
            return supported == extension;
        });

        // Failed to find extension in supported extensions
        if (iter == extensions.end()) {
            return nullptr;
        }

        // Loader supports extensions
        return loader;
    }

    AssetId AssetManager::InsertAsset(std::optional<std::string> const& path, std::unique_ptr<TypeErasedAsset>&& asset)
    {
        uint32_t const id = static_cast<uint32_t>(_assets.size());
        uint32_t const generation = 0;

        _assets.push_back(Entry{ generation, path, std::move(asset) });
        return AssetId{ id, generation };
    }
} // namespace Bonsai
