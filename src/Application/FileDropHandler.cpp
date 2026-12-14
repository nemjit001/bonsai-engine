#include "FileDropHandler.hpp"

#include <Core/Logger.hpp>
#include "Assets/Mesh.hpp"
#include "Components/MeshComponent.hpp"
#include "Components/TransformComponent.hpp"

namespace Bonsai
{
    void FileDropHandler::HandleDroppedFile(Filesystem::Path const& path, AssetManager& assetManager, SceneManager& sceneManager)
    {
        if (path.extension() == ".obj")
        {
            SPDLOG_TRACE("Received a mesh asset file");
            // TODO(nemjit001): Import dropped mesh file and spawn entities containing mesh data
        }
    }
} // namespace Bonsai
