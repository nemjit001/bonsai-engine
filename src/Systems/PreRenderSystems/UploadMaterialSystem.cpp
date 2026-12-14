#include "UploadMaterialSystem.hpp"

#include  <cassert>
#include "Rendering/RenderManager.hpp"

namespace Bonsai
{
    UploadMaterialSystem::UploadMaterialSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void UploadMaterialSystem::Run([[maybe_unused]] double deltaTime, [[maybe_unused]] Scene& scene)
    {
        // TODO(nemjit001): Run material cache upload
    }
} // namespace Bonsai
