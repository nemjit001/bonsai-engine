#pragma once
#ifndef BONSAI_ASSET_MANAGER_INL
#define BONSAI_ASSET_MANAGER_INL

#include "AssetManager.hpp"

namespace Bonsai
{
    template<typename Type>
    std::unique_ptr<Type> AssetLoader<Type>::Load(Filesystem::Path const& path) const
    {
        auto const asset = LoadTypeErased(path);
        if (asset == nullptr) {
            return nullptr;
        }

        if (asset->GetTypeId() != std::type_index(typeid(AssetLoader::AssetType))) {
            return nullptr;
        }

        return std::static_pointer_cast<AssetType>(asset);
    }

    template<typename Type>
    void AssetManager::RegisterLoader(std::unique_ptr<AssetLoader<Type>>&& loader)
    {
        static_assert(std::is_base_of_v<TypeErasedAsset, Type>, "Type must inherit from Asset!");

        // Insert the loader for the asset type
        TypeId const typeId = std::type_index(typeid(Type));
        _loaders.insert_or_assign(typeId, loader);
    }

    template<typename Type>
    std::optional<AssetHandle<Type>> AssetManager::Load(Filesystem::Path const& path)
    {
        static_assert(std::is_base_of_v<TypeErasedAsset, Type>, "Type must inherit from Asset!");

        // Check if a loader exists for this asset type
        TypeId const typeId = std::type_index(typeid(Type));
        if (!_loaders.contains(typeId)) {
            return {};
        }

        // Check if loaded assets already contain the path
        if (_loadedPaths.contains(path)) {
            return AssetHandle<Type>{ _loadedPaths.at(path) };
        }
        
        // Load asset from typed asset loader
        AssetLoader<Type> const* loader = static_cast<AssetLoader<Type>*>(_loaders.at(typeId).get());
        std::unique_ptr<Type> asset = loader->Load(path);

        // Insert new asset into asset storage and cache asset path
        AssetId const assetId = InsertAsset(path, std::move(asset));
        _loadedPaths.insert_or_assign(path, assetId);
        return AssetHandle<Type>{ assetId };
    }

    template<typename Type, typename... Args>
    AssetHandle<Type> AssetManager::Insert(Args&&... args)
    {
        static_assert(std::is_base_of_v<TypeErasedAsset, Type>, "Type must inherit from Asset<>!");

        // Create new asset
        std::unique_ptr<Type> asset = std::make_unique<Type>(std::forward<Args>(args)...);

        // Insert new asset into asset storage
        AssetId const assetId = InsertAsset(std::nullopt, std::move(asset));
        return AssetHandle<Type>{ assetId };
    }

    template<typename Type>
    Type* AssetManager::Get(AssetHandle<Type> const& handle) const
    {
        static_assert(std::is_base_of_v<TypeErasedAsset, Type>, "Type must inherit from Asset<>!");

        // Get asset id
        AssetId const assetId = handle.GetAssetId();
        if (assetId.id >= _assets.size()) {
            return nullptr;
        }

        // Retrieve asset from storage
        auto const& entry = _assets.at(assetId.id);
        if (!entry.has_value() || entry->generation != assetId.generation) {
            return nullptr;
        }

        // Check asset type
        auto* asset = entry->asset.get();
        if (asset == nullptr || asset->GetTypeId() != std::type_index(typeid(Type))) {
            return nullptr;
        }

        // Return stored asset
        return static_cast<Type*>(asset);
    }
} // namespace Bonsai

#endif //BONSAI_ASSET_MANAGER_INL
