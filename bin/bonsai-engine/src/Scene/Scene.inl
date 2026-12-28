#pragma once
#ifndef BONSAI_SCENE_INL
#define BONSAI_SCENE_INL

#include <entt/entt.hpp>
#include "Scene.hpp"

namespace Bonsai
{
    template<typename Type, typename... Args>
    void Scene::AttachComponent(Entity const& entity, Args&&... args)
    {
        _registry.emplace_or_replace<Type>(entity, std::forward<Args>(args)...);
    }

    template<typename Type>
    void Scene::RemoveComponent(Entity const& entity)
    {
        _registry.remove<Type>(entity);
    }

    template<typename Type>
    [[nodiscard]] Type* Scene::GetComponent(Entity const& entity)
    {
        return _registry.try_get<Type>(entity);
    }

    template<typename Type>
    [[nodiscard]] Type const* Scene::GetComponent(Entity const& entity) const
    {
        return _registry.try_get<Type>(entity);
    }

    template<typename Type>
    [[nodiscard]] bool Scene::HasComponent(Entity const& entity) const
    {
        return _registry.try_get<Type>(entity) != nullptr;
    }

    template<typename First, typename... Components, typename... Excluded>
    [[nodiscard]] decltype(auto) Scene::GetView(Exclude<Excluded...> exclude)
    {
        return _registry.view<First, Components...>(exclude);
    }

    template<typename First, typename... Components, typename... Excluded>
    [[nodiscard]] decltype(auto) Scene::GetView(Exclude<Excluded...> exclude) const
    {
        return _registry.view<First, Components...>(exclude);
    }
} // namespace Bonsai

#endif //BONSAI_SCENE_INL
