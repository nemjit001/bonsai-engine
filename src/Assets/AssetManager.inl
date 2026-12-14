#pragma once
#ifndef BONSAI_ASSET_MANAGER_INL
#define BONSAI_ASSET_MANAGER_INL

#include "Assets/AssetHandle.hpp"
#include "Assets/AssetManager.hpp"
#include "Assets/AssetImporter.hpp"

namespace Bonsai
{
    template<typename AssetType>
    AssetHandle<AssetType> AssetManager::Load(Filesystem::Path const& path)
    {
        static_assert(std::is_base_of_v<IAssetType, AssetType>, "AssetType must inherit from the IAssetType interface!");

        // Check if asset already exists in the asset manager
        if (_assetPaths.contains(path))
        {
            AssetId const assetId = _assetPaths.at(path);
            AssetManagerEntry& entry = _assets.at(assetId);
            entry.refCount += 1;
            return AssetHandle<AssetType>(assetId, this);
        }

        // Import asset using templated asset importer.
        std::shared_ptr<AssetType> assetPtr = AssetImporter<AssetType>::Import(path);
        if (!assetPtr) {
            return {};
        }

        // Allocate new asset handle and cache asset path
        AssetHandle<AssetType> const handle = CreateAssetHandle<AssetType>(assetPtr, path);
        return handle;
    }

    template<typename AssetType, typename... Args>
    AssetHandle<AssetType> AssetManager::Create(Args&&... args)
    {
        static_assert(std::is_base_of_v<IAssetType, AssetType>, "AssetType must inherit from the IAssetType interface!");

        // Create a new asset pointer and allocate a handle.
        std::shared_ptr<IAssetType> const assetPtr = std::make_shared<AssetType>(std::forward<Args>(args)...);
        return CreateAssetHandle<AssetType>(assetPtr, {});
    }

    template<typename AssetType>
    void AssetManager::Remove(AssetHandle<AssetType> const& handle)
    {
        static_assert(std::is_base_of_v<IAssetType, AssetType>, "AssetType must inherit from the IAssetType interface!");

        // Cannot remove asset that does not exist
        if (!AssetExists(handle)) {
            return;
        }

        // Decrement entry refcount
        AssetManagerEntry& entry = _assets.at(handle.GetAssetId());
        entry.refCount -= 1;
        if (entry.refCount == 0)
        {
            // Erase asset data from cache
            AssetId const assetId = handle.GetAssetId();
            if (entry.assetPath.has_value()) {
                _assetPaths.erase(entry.assetPath.value());
            }
            _assets.erase(assetId);
        }
    }
    
    template<typename AssetType>
    std::shared_ptr<AssetType> AssetManager::GetAsset(AssetHandle<AssetType> const& handle) const
    {
        static_assert(std::is_base_of_v<IAssetType, AssetType>, "AssetType must inherit from the IAssetType interface!");

        // Cannot get an asset that does not exist.
        if (!AssetExists(handle)) {
            return {};
        }

        // Return found asset, cast to base type.
        AssetManagerEntry const& entry = _assets.at(handle.GetAssetId());
        return std::dynamic_pointer_cast<AssetType>(entry.asset);
    }

    template<typename AssetType>
    std::optional<Filesystem::Path> AssetManager::GetAssetPath(AssetHandle<AssetType> const& handle) const
    {
        static_assert(std::is_base_of_v<IAssetType, AssetType>, "AssetType must inherit from the IAssetType interface!");

        // Cannot get an asset that does not exist.
        if (!AssetExists(handle)) {
            return {};
        }

        // Return found asset path
        AssetManagerEntry const& entry = _assets.at(handle.GetAssetId());
        return entry.assetPath;
    }

    template<typename AssetType>
    bool AssetManager::AssetExists(AssetHandle<AssetType> const& handle) const
    {
        auto const iter = _assets.find(handle.GetAssetId());
        if (iter == _assets.end()) {
            return false;
        }

        AssetManagerEntry const& entry = iter->second;
        return entry.asset != nullptr && entry.refCount > 0;
    }

    template<typename AssetType>
    AssetHandle<AssetType> AssetManager::CreateAssetHandle(std::shared_ptr<IAssetType> const& asset, std::optional<Filesystem::Path> const& assetPath)
    {
        static_assert(std::is_base_of_v<IAssetType, AssetType>, "AssetType must inherit from the IAssetType interface!");

        // Get next asset id
        AssetId const assetId = _maxAssetId;
        _maxAssetId += 1;

        // Create asset manager entry
        AssetManagerEntry const entry{
            asset,
            assetPath,
            1
        };

        // Insert asset into cache
        _assets.insert({ assetId, entry });

        // Insert path if it exists
        if (assetPath.has_value()) {
            _assetPaths.insert({ assetPath.value(), assetId });
        }

        // Return new asset handle
        return AssetHandle<AssetType>(assetId, this);
    }
} // namespace Bonsai

#endif //BONSAI_ASSET_MANAGER_INL
