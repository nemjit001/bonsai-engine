#include "UploadRenderWorldSystem.hpp"

#include <cassert>
#include <Core/Logger.hpp>
#include "Rendering/RenderManager.hpp"

namespace Bonsai
{
    UploadRenderWorldSystem::UploadRenderWorldSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void UploadRenderWorldSystem::Run([[maybe_unused]] double deltaTime, Scene& scene)
    {
        // TODO(nemjit001): Run render world upload
    }
} // namespace Bonsai
