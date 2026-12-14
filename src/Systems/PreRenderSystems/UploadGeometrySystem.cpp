#include "UploadGeometrySystem.hpp"

#include <cassert>
#include "Rendering/RenderManager.hpp"

namespace Bonsai
{
    UploadGeometrySystem::UploadGeometrySystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void UploadGeometrySystem::Run([[maybe_unused]] double deltaTime, [[maybe_unused]] Scene& scene)
    {
        // TODO(nemjit001): Run geometry cache upload
    }
} // namespace Bonsai
