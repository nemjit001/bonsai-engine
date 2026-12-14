#include "GeometryRenderSystem.hpp"

#include <cassert>
#include <Core/Logger.hpp>

namespace Bonsai
{
    GeometryRenderSystem::GeometryRenderSystem(RenderManager* renderManager)
        :
        _renderManager(renderManager)
    {
        assert(_renderManager != nullptr && "renderManager was null!");
    }

    void GeometryRenderSystem::Run([[maybe_unused]] double deltaTime, Scene& scene)
    {
        // TODO(nemjit001): Record draw commands for opaque and transparent geometry
    }
} // namespace Bonsai
