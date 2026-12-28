#include "Scene.hpp"

namespace Bonsai
{
    Scene::Scene() = default;
    Scene::~Scene() = default;

    Entity Scene::Spawn()
    {
        return _registry.create();
    }

    void Scene::Destroy(Entity const& entity)
    {
        _registry.destroy(entity);
    }

    void Scene::Clear()
    {
        _registry.clear();
    }
} // namespace Bonsai
