#include "AssetManager.hpp"

#include <Core/Logger.hpp>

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
        BONSAI_LOG_TRACE("Initialized AssetManager");
        return new AssetManager();
    }

    AssetId AssetManager::InsertAsset(std::optional<Filesystem::Path> const& path, std::unique_ptr<TypeErasedAsset>&& asset)
    {
        uint32_t const id = static_cast<uint32_t>(_assets.size());
        uint32_t const generation = 0;

        _assets.push_back(Entry{ generation, path, std::move(asset) });
        return AssetId{ id, generation };
    }
} // namespace Bonsai
