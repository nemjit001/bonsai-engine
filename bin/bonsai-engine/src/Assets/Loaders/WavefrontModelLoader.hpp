#pragma once
#ifndef BONSAI_WAVEFRONT_MODEL_LOADER_HPP
#define BONSAI_WAVEFRONT_MODEL_LOADER_HPP

#include <array>
#include <tiny_obj_loader.h>
#include "Assets/AssetManager.hpp"
#include "Assets/Model.hpp"

namespace Bonsai
{
    using namespace std::literals;

    /// @brief The WavefrontModelLoader implements model loading for wavefront OBJ files.
    class WavefrontModelLoader final : public AssetLoader<Model>
    {
    public:
        std::unique_ptr<TypeErasedAsset> LoadTypeErased(
            AssetLoadContext const& loadContext,
            Filesystem::Path const& path,
            std::optional<std::string_view> const& subresource
        ) const override final;

        std::string_view const* GetSupportedExtensions(size_t& outCount) const override final;

    protected:
        /// @brief Convert a tiny obj material to a Bonsai material.
        /// @param loadContext Asset load context.
        /// @param inMaterial tinyobj Material to convert.
        /// @return The equivalent Bonsai material.
        static Material FromTinyObjMaterial(AssetLoadContext const& loadContext, tinyobj::material_t const& inMaterial);

    private:
        static constexpr std::array SupportedExtensions = {
            ".obj"sv,
        };
    };
} // namespace Bonsai

#endif //BONSAI_WAVEFRONT_MODEL_LOADER_HPP
