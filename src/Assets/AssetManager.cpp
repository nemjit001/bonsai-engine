#include "AssetManager.hpp"

#include <cassert>

namespace Bonsai
{
    StrongAssetHandle::StrongAssetHandle(AssetId assetId, AssetManager* owner)
        :
        _assetId(assetId),
        _owner(owner)
    {
        //
    }

    StrongAssetHandle::~StrongAssetHandle()
    {
        if (_assetId != InvalidAssetId && _owner != nullptr) {
            _owner->RemoveAsset(_assetId);
        }
    }

    std::optional<Filesystem::Path> StrongAssetHandle::GetPath() const
    {
        if (_owner != nullptr) {
            return _owner->GetPath(_assetId);
        }

        return {};
    }

    std::optional<Filesystem::Path> AssetManager::GetPath(AssetId const& assetId) const
    {
        if (assetId < _assets.size()) {
            return _assets[assetId].path;
        }

        return std::nullopt;
    }

    AssetId AssetManager::InsertAsset(std::optional<Filesystem::Path> path, std::shared_ptr<AssetType> const& asset)
    {
        // Attempt to reuse freed asset entries
        if (!_freeList.empty())
        {
            AssetId const assetId = _freeList.back();
            _freeList.pop_back();

            AssetEntry const entry {
                path,
                asset,
                1,
            };

            _assets[assetId] = entry;
            return assetId;
        }

        // Allocate new entry
        AssetEntry const entry {
            path,
            asset,
            1,
        };

        AssetId const assetId = static_cast<AssetId>(_assets.size());
        _assets.emplace_back(entry);
        return assetId;
    }

    void AssetManager::RemoveAsset(AssetId const& assetId)
    {
        if (assetId >= _assets.size()) {
            return;
        }

        // Decrement refcount and free asset data
        AssetEntry& entry = _assets[assetId];
        entry.refCount -= 1;
        if (entry.refCount == 0)
        {
            _assets[assetId] = AssetEntry{};
            _freeList.push_back(assetId);
        }
    }
} // namespace Bonsai
