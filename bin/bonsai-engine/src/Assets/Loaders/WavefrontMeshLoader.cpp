#include "WavefrontMeshLoader.hpp"

#include "Assets/Model.hpp"

namespace Bonsai
{
    std::unique_ptr<TypeErasedAsset> WavefrontMeshLoader::LoadTypeErased(
        AssetLoadContext const& loadContext,
        Filesystem::Path const& path,
        std::optional<std::string_view> const& subresource
    ) const
    {
        // Check if there is a subresource to load
        if (!subresource.has_value()) {
            return {};
        }

        // Load parent model file
        std::optional<AssetHandle<Model>> const modelAsset = loadContext.assetManager->Load<Model>(path);
        if (!modelAsset.has_value()) {
            return {};
        }

        // Retrieve requested mesh from the model
        Model const* model = loadContext.assetManager->Get(modelAsset.value());
        assert(model != nullptr && "Existing model asset was null!");

        size_t shapeCount = 0;
        Shape const* shapes = model->GetShapes(shapeCount);
        for (size_t i = 0; i < shapeCount; i++)
        {
            auto const& shape = shapes[i];
            if (shape.name == *subresource && shape.mesh.has_value())
            {
                // This explicitly creates a *new* asset from the already loaded mesh.
                // FIXME(nemjit001): Eventually provide support for just returning the already stored asset
                Mesh* storedMesh = loadContext.assetManager->Get(shape.mesh.value());
                return std::make_unique<Mesh>(*storedMesh);
            }
        }

        // Could not find requested shape
        return {};
    }

    std::string_view const* WavefrontMeshLoader::GetSupportedExtensions(size_t& outCount) const
    {
        outCount = SupportedExtensions.size();
        return SupportedExtensions.data();
    }
} // namespace Bonsai
