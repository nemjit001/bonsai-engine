#include "Scene.hpp"

namespace Bonsai
{
    Scene::Scene()
        :
        _registry(std::make_unique<entt::registry>())
    {
        //
    }

    void Scene::Clear()
    {
        _registry->clear();
    }
} // namespace Bonsai
