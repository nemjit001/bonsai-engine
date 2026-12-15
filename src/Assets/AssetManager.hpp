#pragma once
#ifndef BONSAI_ASSET_MANAGER_HPP
#define BONSAI_ASSET_MANAGER_HPP

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>
#include <Core/Filesystem.hpp>
#include <Core/Hash.hpp>
#include "Assets/AssetType.hpp"

namespace Bonsai
{
    class AssetManager;

    /// @brief A StrongAssetHandle holds an asset resource in an asset manager. The resource will get removed from the asset manager
    /// when the StrongAssetHandle is destroyed.
    class StrongAssetHandle
    {
    public:
        friend std::hash<StrongAssetHandle>;
        static constexpr AssetId InvalidAssetId = ~0;

        StrongAssetHandle() = default;
        StrongAssetHandle(AssetId assetId, AssetManager* owner);
        ~StrongAssetHandle();

        StrongAssetHandle(StrongAssetHandle const&) = delete;
        StrongAssetHandle& operator=(StrongAssetHandle const&) = delete;

        bool operator==(StrongAssetHandle const&) const = default;
        bool operator!=(StrongAssetHandle const&) const = default;

        /// @brief Get the asset id.
        /// @return The asset id.
        AssetId GetAssetId() const { return _assetId; }

        /// @brief Get the owning asset manager.
        /// @return The asset manager.
        AssetManager* GetOwner() const { return _owner; }

        /// @brief Get the asset path.
        /// @return The asset path, if it exists.
        std::optional<Filesystem::Path> GetPath() const;

        /// @brief Get the held asset from the asset manager.
        /// @return A pointer to the held asset.
        template<typename Type>
        std::shared_ptr<Type> GetAsset() const;

    private:
        AssetId _assetId = InvalidAssetId;
        AssetManager* _owner = nullptr;
    };

    /// @brief The Asset Handle refers to an Asset Type stored in an asset manager.
    template<typename Type>
    class AssetHandle
    {
    public:
        static_assert(std::is_base_of_v<AssetType, Type>, "Type must inherit from the AssetType interface!");
        friend std::hash<AssetHandle<Type>>;

        AssetHandle(std::shared_ptr<StrongAssetHandle> const& assetHandle = nullptr);

        bool operator==(AssetHandle<Type> const& other) const;
        bool operator!=(AssetHandle<Type> const& other) const;

        /// @brief Get the asset id.
        /// @return The asset id.
        AssetId GetAssetId() const;

        /// @brief Get the asset path.
        /// @return The asset path, if it exists.
        std::optional<Filesystem::Path> GetPath() const;

        /// @brief Get the held asset from the asset manager.
        /// @return A pointer to the held asset.
        std::shared_ptr<Type> GetAsset() const;

        /// @brief Check if the asset handle is valid, i.e. it holds a valid strong asset handle.
        /// @return `true` if the asset handle is valid.
        bool IsValid() const;

    private:
        std::shared_ptr<StrongAssetHandle> _assetHandle = nullptr;
    };

    /// @brief The Asset Manager handles the loading of assets in a centralized place.
    class AssetManager
    {
    public:
        friend StrongAssetHandle;

        /// @brief Load an asset from disk.
        /// @tparam AssetType Type of the asset to load.
        /// @param path Path to load asset from.
        /// @return An asset handle that refers to the asset type.
        template<typename Type>
        AssetHandle<Type> Load(Filesystem::Path const& path);

        /// @brief Create an asset in the asset manager.
        /// @tparam AssetType Type of the asset to create.
        /// @tparam Args Asset ctor arg types.
        /// @param args Asset ctor args.
        /// @return An asset handle that refers to the asset type.
        template<typename Type, typename... Args>
        AssetHandle<Type> Create(Args&&... args);

        /// @brief Get the asset path for an asset id.
        /// @param assetId Asset id to query path for.
        /// @return The asset path, if it exists.
        std::optional<Filesystem::Path> GetPath(AssetId const& assetId) const;

        /// @brief Get an asset by its asset id.
        /// @param assetId Asset id to query.
        /// @return A pointer to the asset.
        template<typename Type>
        std::shared_ptr<Type> GetAssetById(AssetId const& assetId) const;

        /// @brief Get an asset by tis asset handle.
        /// @param handle Handle to the asset.
        /// @return A pointer to the asset.
        template<typename Type>
        std::shared_ptr<Type> GetAsset(AssetHandle<Type> const& handle) const;

    private:
        /// @brief Insert an asset into the asset manager.
        /// @param path Optional path to the inserted asset.
        /// @param asset Asset to insert.
        /// @return The asset id for the asset.
        AssetId InsertAsset(std::optional<Filesystem::Path> path, std::shared_ptr<AssetType> const& asset);

        /// @brief Remove an asset from the asset manager.
        /// @param assetId Asset id to remove.
        void RemoveAsset(AssetId const& assetId);

    private:
        struct AssetEntry
        {
            std::optional<Filesystem::Path> path;
            std::shared_ptr<AssetType> asset;
            uint32_t refCount;
        };

        std::unordered_map<Filesystem::Path, AssetId> _loadedPaths;
        std::vector<AssetEntry> _assets;
        std::vector<AssetId> _freeList;
    };
} // namespace Bonsai

template<>
struct std::hash<Bonsai::StrongAssetHandle>
{
    constexpr size_t operator()(Bonsai::StrongAssetHandle const& val) const noexcept
    {
        // Combine hashes of asset id and owner pointer
        size_t seed = 0;
        Bonsai::HashCombine(seed, val._assetId);
        Bonsai::HashCombine(seed, val._owner);
        return seed;
    }
};

template<typename Type>
struct std::hash<Bonsai::AssetHandle<Type>>
{
    constexpr size_t operator()(Bonsai::AssetHandle<Type> const& val) const noexcept
    {
        if (val._assetHandle != nullptr) {
            return std::hash<Bonsai::StrongAssetHandle>{}(*val._assetHandle);
        }

        return 0;
    }
};

#include "AssetManager.inl"
#endif //BONSAI_ASSET_MANAGER_HPP
