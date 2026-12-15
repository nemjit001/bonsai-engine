#pragma once
#ifndef BONSAI_ASSET_MANAGER_INL
#define BONSAI_ASSET_MANAGER_INL

#include "Assets/AssetManager.hpp"
#include "Assets/AssetImporter.hpp"

namespace Bonsai
{
    template<typename Type>
    std::shared_ptr<Type> StrongAssetHandle::GetAsset() const
    {
        if (_owner != nullptr) {
            return _owner->GetAssetById<Type>(_assetId);
        }

        return nullptr;
    }

    template<typename Type>
    AssetHandle<Type>::AssetHandle(std::shared_ptr<StrongAssetHandle> const& assetHandle)
        :
        _assetHandle(assetHandle)
    {
        //
    }

    template<typename Type>
    bool AssetHandle<Type>::operator==(AssetHandle<Type> const& other) const
    {
        if (_assetHandle == nullptr || other._assetHandle == nullptr) {
            return _assetHandle == other._assetHandle;
        }

        return *_assetHandle == *other._assetHandle;
    }
    
    template<typename Type>
    bool AssetHandle<Type>::operator!=(AssetHandle<Type> const& other) const
    {
        return !(*this == other);
    }

    template<typename Type>
    AssetId AssetHandle<Type>::GetAssetId() const
    {
        if (_assetHandle == nullptr) {
            return StrongAssetHandle::InvalidAssetId;
        }

        return _assetHandle->GetAssetId();
    }

    template<typename Type>
    std::optional<Filesystem::Path> AssetHandle<Type>::GetPath() const
    {
        if (_assetHandle == nullptr) {
            return std::nullopt;
        }

        return _assetHandle->GetPath();
    }

    template<typename Type>
    std::shared_ptr<Type> AssetHandle<Type>::GetAsset() const
    {
        if (_assetHandle != nullptr) {
            return _assetHandle->GetAsset<Type>();
        }

        return nullptr;
    }

    template<typename Type>
    bool AssetHandle<Type>::IsValid() const
    {
        if (_assetHandle == nullptr) {
            return false;
        }

        return _assetHandle->GetAssetId() != StrongAssetHandle::InvalidAssetId
            && _assetHandle->GetOwner() != nullptr;
    }

    template<typename Type>
    AssetHandle<Type> AssetManager::Load(Filesystem::Path const& path)
    {
        static_assert(std::is_base_of_v<AssetType, Type>, "Type must inherit from the AssetType interface!");

        // Check if asset was loaded before
        auto const iter = _loadedPaths.find(path);
        if (iter != _loadedPaths.end())
        {
            AssetId const assetId = iter->second;
            AssetEntry& entry = _assets[assetId];
            entry.refCount += 1;
            return AssetHandle<Type>(std::make_shared<StrongAssetHandle>(assetId, this));
        }

        // Import new asset
        auto const asset = AssetImporter<Type>::Import(path);
        if (!asset) {
            return {};
        }

        AssetId const assetId = InsertAsset(path, asset);
        _loadedPaths.insert({ path, assetId });
        return AssetHandle<Type>(std::make_shared<StrongAssetHandle>(assetId, this));
    }

    template<typename Type, typename... Args>
    AssetHandle<Type> AssetManager::Create(Args&&... args)
    {
        static_assert(std::is_base_of_v<AssetType, Type>, "Type must inherit from the AssetType interface!");

        auto const asset = std::make_shared<Type>(std::forward<Args>(args)...);
        AssetId const assetId = InsertAsset(std::nullopt, asset);
        return AssetHandle<Type>(std::make_shared<StrongAssetHandle>(assetId, this));
    }

    template<typename Type>
    std::shared_ptr<Type> AssetManager::GetAssetById(AssetId const& assetId) const
    {
        if (assetId < _assets.size()) {
            return std::dynamic_pointer_cast<Type>(_assets[assetId].asset);
        }

        return nullptr;
    }

    template<typename Type>
    std::shared_ptr<Type> AssetManager::GetAsset(AssetHandle<Type> const& handle) const
    {
        return GetAssetById(handle.GetAssetId());
    }
} // namespace Bonsai

#endif //BONSAI_ASSET_MANAGER_INL
