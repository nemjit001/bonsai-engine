#include "UploadTextureSystem.hpp"

#include "Rendering/RenderManager.hpp"

namespace Bonsai
{
    UploadTextureSystem::UploadTextureSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void UploadTextureSystem::Run([[maybe_unused]] double deltaTime, [[maybe_unused]] Scene& scene)
    {
        // TODO(nemjit001): Run texture cache upload
    }
} // namespace Bonsai