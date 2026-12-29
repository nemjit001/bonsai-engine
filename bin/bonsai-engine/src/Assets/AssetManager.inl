#pragma once
#ifndef BONSAI_ASSET_MANAGER_INL
#define BONSAI_ASSET_MANAGER_INL

#include "AssetManager.hpp"

namespace Bonsai
{
    template<typename Type>
    void AssetManager::RegisterLoader(std::unique_ptr<AssetLoader<Type>>&& loader)
    {
        // Insert the loader for the asset type
        TypeId const typeId = loader->GetAssetTypeId();
        _loaders.insert_or_assign(typeId, std::move(loader));
    }

    template<typename Type>
    std::unique_ptr<Type> AssetLoader<Type>::Load(
        AssetLoadContext const& loadContext,
        Filesystem::Path const& path,
        std::optional<std::string_view> const& subresource
    ) const
    {
        auto asset = LoadTypeErased(loadContext, path, subresource);
        if (asset == nullptr) {
            return nullptr;
        }

        if (asset->GetTypeId() != std::type_index(typeid(AssetLoader::AssetType))) {
            return nullptr;
        }

        return std::unique_ptr<Type>(static_cast<Type*>(asset.release()));
    }

    template<typename Type>
    TypeId AssetLoader<Type>::GetAssetTypeId() const
    {
        return std::type_index(typeid(Type));
    }

    template<typename Type>
    std::optional<AssetHandle<Type>> AssetManager::Load(Filesystem::Path const& path, std::optional<std::string_view> const& subresource)
    {
        static_assert(std::is_base_of_v<TypeErasedAsset, Type>, "Type must inherit from Asset!");

        // Check if a loader exists for this asset type
        TypeId const typeId = std::type_index(typeid(Type));
        Filesystem::Path const fileExtension = path.extension();
        AssetLoader<Type> const* loader = static_cast<AssetLoader<Type> const*>(GetLoaderByTypeIdAndExtension(typeId, fileExtension.string()));
        if (!loader) {
            return {};
        }

        // Construct path key
        std::string assetPath = path.string();
        if (subresource.has_value()) {
            assetPath.append(*subresource);
        }

        // Check if loaded assets already contain the path
        if (_loadedPaths.contains(assetPath)) {
            return AssetHandle<Type>{ _loadedPaths.at(assetPath) };
        }
        
        // Load asset from typed asset loader
        AssetLoadContext const loadContext {
            this, /* assetManager */
            path.parent_path(), /* basePath */
        };

        std::unique_ptr<Type> asset = loader->Load(loadContext, path, subresource);
        if (!asset) {
            return {};
        }

        // Insert new asset into asset storage and cache asset path
        AssetId const assetId = InsertAsset(assetPath, std::move(asset));
        _loadedPaths.insert_or_assign(assetPath, assetId);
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
