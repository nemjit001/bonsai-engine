#include "Scene.hpp"

namespace Bonsai
{
    Scene::Scene(std::unique_ptr<RenderWorld>&& renderWorld)
        :
        _registry(std::make_unique<entt::registry>()),
        _renderWorld(std::move(renderWorld))
    {
        assert(_registry != nullptr && "registry was null!");
        assert(_renderWorld != nullptr && "renderWorld was null!");
    }

    void Scene::Clear()
    {
        _registry->clear();
        _renderWorld->Clear();
    }
} // namespace Bonsai
