#include "AssetManager.hpp"

#include <Core/Logger.hpp>
#include "Assets/Loaders/WavefrontMeshLoader.hpp"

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

    AssetManager* AssetManager::Create()
    {
        BONSAI_LOG_TRACE("Initializing AssetManager");
        auto* assetManager = new AssetManager();

        // Register default asset loaders
        assetManager->RegisterLoader(std::make_unique<WavefrontMeshLoader>());

        BONSAI_LOG_TRACE("Initialized AssetManager");
        return assetManager;
    }

    void AssetManager::RegisterLoader(std::unique_ptr<TypeErasedAssetLoader>&& loader)
    {
        // Insert the loader for the asset type
        TypeId const typeId = loader->GetAssetTypeId();
        _loaders.insert_or_assign(typeId, std::move(loader));
    }

    AssetId AssetManager::InsertAsset(std::optional<Filesystem::Path> const& path, std::unique_ptr<TypeErasedAsset>&& asset)
    {
        uint32_t const id = static_cast<uint32_t>(_assets.size());
        uint32_t const generation = 0;

        _assets.push_back(Entry{ generation, path, std::move(asset) });
        return AssetId{ id, generation };
    }
} // namespace Bonsai
