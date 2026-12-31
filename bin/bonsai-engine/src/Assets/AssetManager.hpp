#pragma once
#ifndef BONSAI_ASSET_MANAGER_HPP
#define BONSAI_ASSET_MANAGER_HPP

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <Core/Filesystem.hpp>
#include "Application/AppSubsystem.hpp"
#include "Assets/Asset.hpp"

namespace Bonsai
{
    /// @brief AssetId with generation tracking.
    struct AssetId
    {
        uint64_t id         : 32;
        uint64_t generation : 32;
    };

    /// @brief A strongly typed AssetHandle for accessing assets in the AssetManager.
    template<typename Type>
    class AssetHandle
    {
    public:
        explicit constexpr AssetHandle(AssetId const id = {})
            : _id(id) {}

        /// @brief Get the AssetId for the asset handle.
        /// @return The asset id.
        [[nodiscard]] AssetId GetAssetId() const { return _id; }

        bool operator==(AssetHandle const& rhs) const noexcept { return _id.id == rhs._id.id && _id.generation == rhs._id.generation; }
        bool operator!=(AssetHandle const& rhs) const noexcept { return !(*this == rhs); }

    private:
        AssetId _id = {};
    };

    /// @brief The AssetLoadContext is used for loading asset dependencies during asset loading.
    struct AssetLoadContext
    {
        class AssetManager* assetManager;   //< asset manager used to load asset
        Filesystem::Path basePath;          //< base path of first loaded asset
    };

    /// @brief The TypeErasedAssetLoader interface provides asset loading behaviour for asset files.
    class TypeErasedAssetLoader
    {
    public:
        virtual ~TypeErasedAssetLoader() = default;

        /// @brief Load a type erased asset from a file path.
        /// @param loadContext Asset load context for loading asset dependencies.
        /// @param path Path to load asset from.
        /// @param subresource Asset subresource to load.
        /// @return The type erased asset.
        virtual std::unique_ptr<TypeErasedAsset> LoadTypeErased(
            AssetLoadContext const& loadContext,
            Filesystem::Path const& path,
            std::optional<std::string_view> const& subresource
        ) const = 0;

        /// @brief Get a list of supported file extensions of this asset loader.
        /// @param outCount Output number of elements in the extensions array.
        /// @return The list of supported file extensions.
        virtual std::string_view const* GetSupportedExtensions(size_t& outCount) const = 0;

        /// @brief Get the type id for the asset type loaded by this asset loader.
        /// @return The asset type id.
        virtual TypeId GetAssetTypeId() const = 0;
    };

    /// @brief The templated AssetLoader class provides asset loading for typed assets.
    /// @tparam Type AssetType to load.
    template<typename Type>
    class AssetLoader : public TypeErasedAssetLoader
    {
    public:
        static_assert(std::is_base_of_v<TypeErasedAsset, Type>, "Type must inherit from Asset<>!");
        using AssetType = Type;

        /// @brief Load an asset from a file path.
        /// @param loadContext Asset load context for loading asset dependencies.
        /// @param path Path to load the asset from.
        /// @param subresource Asset subresource to load.
        /// @return The loaded asset.
        std::unique_ptr<AssetType> Load(
            AssetLoadContext const& loadContext,
            Filesystem::Path const& path,
            std::optional<std::string_view> const& subresource
        ) const;

        TypeId GetAssetTypeId() const override final;
    };

    /// @brief The AssetManager provides asset management functionality for Bonsai.
    class AssetManager : public AppSubsystem
    {
    private:
        AssetManager();

    public:
        ~AssetManager() override;

        /// @brief Create a AssetManager.
        /// @return The new AssetManager;
        [[nodiscard]] static std::unique_ptr<AssetManager> Create();

        /// @brief Register an asset loader with the asset manager.
        /// @param loader Asset loader to register.
        template<typename Type>
        void RegisterLoader(std::unique_ptr<AssetLoader<Type>>&& loader);

        /// @brief Load an asset from a file path.
        /// @param path Path to load the asset from.
        /// @param subresource Asset subresource to load. Useful for e.g. loading only a part of a mesh.
        /// @return A handle to the loaded asset.
        template<typename Type>
        std::optional<AssetHandle<Type>> Load(Filesystem::Path const& path, std::optional<std::string_view> const& subresource = {});

        /// @brief Insert an asset in the asset manager.
        /// @return A handle to the loaded asset.
        template<typename Type, typename... Args>
        AssetHandle<Type> Insert(Args&&... args);

        /// @brief Get an asset from the asset manager.
        /// @param handle Handle to the asset to retrieve.
        /// @return A pointer to the requested asset.
        template<typename Type>
        Type* Get(AssetHandle<Type> const& handle) const;

    private:
        /// @brief Get an asset loader by its asset type id and a required extension.
        /// @param typeId Type id for the asset to load.
        /// @param extension Extension of the asset path.
        /// @return An asset loader, or nullptr if no supported loaders are available.
        TypeErasedAssetLoader const* GetLoaderByTypeIdAndExtension(TypeId const& typeId, std::string_view const& extension) const;

        /// @brief Insert an asset in the internal asset storage.
        /// @param path Optional path to the asset.
        /// @param asset Asset to insert.
        /// @return The assigned asset id in the storage,
        AssetId InsertAsset(std::optional<std::string> const& path, std::unique_ptr<TypeErasedAsset>&& asset);

    private:
        /// @brief Asset manager entry.
        struct Entry
        {
            uint32_t generation = 0;
            std::optional<std::string> path = {};
            std::unique_ptr<TypeErasedAsset> asset = nullptr;
        };

        std::unordered_map<TypeId, std::unique_ptr<TypeErasedAssetLoader>> _loaders;
        std::unordered_map<std::string, AssetId> _loadedPaths;
        std::vector<std::optional<Entry>> _assets;
    };
} // namespace Bonsai

#include "AssetManager.inl"
#endif //BONSAI_ASSET_MANAGER_HPP
