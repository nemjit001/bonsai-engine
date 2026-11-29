#include "Scene.hpp"

#include "Systems/SystemRegistry.hpp"

namespace Bonsai
{
    void Scene::Tick(double deltaTime, SystemRegistry const& systemRegistry)
    {
        systemRegistry.RunSystems(deltaTime, _registry);
    }

    void Scene::Clear()
    {
        _registry.clear();
    }
} // namespace Bonsai
