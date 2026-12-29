#pragma once
#ifndef BONSAI_WAVEFRONT_MESH_LOADER_HPP
#define BONSAI_WAVEFRONT_MESH_LOADER_HPP

#include <array>
#include "Assets/AssetManager.hpp"
#include "Assets/Mesh.hpp"

namespace Bonsai
{
    using namespace std::literals;

    /// @brief The WavefrontMeshLoader implements mesh loading for wavefront OBJ files.
    class WavefrontMeshLoader final : public AssetLoader<Mesh>
    {
    public:
        std::unique_ptr<TypeErasedAsset> LoadTypeErased(
            AssetLoadContext const& loadContext,
            Filesystem::Path const& path,
            std::optional<std::string_view> const& subresource
        ) const override final;

        std::string_view const* GetSupportedExtensions(size_t& outCount) const override final;

    private:
        static constexpr std::array SupportedExtensions = {
            ".obj"sv,
        };
    };
} // namespace Bonsai

#endif //BONSAI_WAVEFRONT_MESH_LOADER_HPP
