#pragma once
#ifndef BONSAI_SCENE_HPP
#define BONSAI_SCENE_HPP

#include <functional>
#include <entt/entt.hpp>

#define BONSAI_COMPONENT_TAG(TagName)  struct TagName { int8_t __dummy; };

namespace Bonsai
{
    /// @brief The Entity represents a scene entity.
    using Entity = entt::entity;
    /// @brief The Exclude type represents an excluding component filter.
    template<typename... Types>
    using Exclude = entt::exclude_t<Types...>;

    /// @brief The NullEntity is used to mark invalid entities.
    static constexpr Entity NullEntity = entt::null;

    /// @brief The Scene contains the runtime representation of Bonsai entities.
    class Scene
    {
    public:
        Scene();
        ~Scene();

        Scene(Scene const&) = delete;
        Scene& operator=(Scene const&) = delete;

        /// @brief Spawn an entity.
        /// @return The newly spawned entity.
        Entity Spawn();

        /// @brief Destroy an entity.
        /// @param entity Entity to destroy.
        void Destroy(Entity const& entity);

        /// @brief Clear the scene data.
        void Clear();

        /// @brief Attach a component type to an entity.
        /// @param entity Entity to attach component to.
        template<typename Type, typename... Args>
        void AttachComponent(Entity const& entity, Args&&... args);

        /// @brief Remove a component type from an entity.
        /// @param entity Entity to remove component from.
        template<typename Type>
        void RemoveComponent(Entity const& entity);

        /// @brief Get a component attached to an entity.
        /// @param entity Entity to get component for.
        /// @return A pointer to the component.
        template<typename Type>
        [[nodiscard]] Type* GetComponent(Entity const& entity);

        /// @brief Get a component attached to an entity.
        /// @param entity Entity to get component for.
        /// @return A pointer to the component.
        template<typename Type>
        [[nodiscard]] Type const* GetComponent(Entity const& entity) const;

        /// @brief Check a component is attached to an entity.
        /// @param entity Entity to query.
        /// @return `true` if the entity has the component.
        template<typename Type>
        [[nodiscard]] bool HasComponent(Entity const& entity) const;

        /// @brief Get a view of components in the scene.
        /// @param exclude Excluded components.
        /// @return The view.
        template<typename First, typename... Components, typename... Excluded>
        [[nodiscard]] decltype(auto) GetView(Exclude<Excluded...> exclude = Exclude{});

        /// @brief Get a view of components in the scene.
        /// @param exclude Excluded components.
        /// @return The view.
        template<typename First, typename... Components, typename... Excluded>
        [[nodiscard]] decltype(auto) GetView(Exclude<Excluded...> exclude = Exclude{}) const;

    private:
        entt::registry _registry;
    };
} // namespace Bonsai

#include "Scene.inl"
#endif //BONSAI_SCENE_HPP
