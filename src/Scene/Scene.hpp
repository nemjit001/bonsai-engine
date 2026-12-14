#pragma once
#ifndef BONSAI_SCENE_HPP
#define BONSAI_SCENE_HPP

#include <memory>
#include <entt/entt.hpp>
#include "Rendering/RenderWorld.hpp"

namespace Bonsai
{
    /// @brief The Scene contains the runtime representation of scene entities in Bonsai.
    class Scene
    {
    protected:
        Scene() = default;

    public:
        explicit Scene(std::unique_ptr<RenderWorld>&& renderWorld);

        /// @brief Clear the scene data, resulting in an empty scene.
        void Clear();

        /// @brief Serialization function for scene data. Used with serialization archives.
        /// @tparam Archive 
        /// @param archive 
        template<typename Archive>
        void serialize(Archive& archive);

        /// @brief Get the underlying scene ECS registry.
        /// @return The scene ECS registry.
        entt::registry& GetRegistry() { return *_registry; }

        /// @brief Get the underlying render world.
        /// @return The scene render world.
        RenderWorld& GetRenderWorld() { return *_renderWorld; }

    private:
        std::unique_ptr<entt::registry> _registry = nullptr;
        std::unique_ptr<RenderWorld> _renderWorld = nullptr;
    };

    template<typename Archive>
    void Scene::serialize(Archive& archive)
    {
        // TODO(nemjit001): serialize the entt::registry using an entt::snapshot, figure out how the snapshot archiving works.
        archive();
    }
} // namespace Bonsai

#endif //BONSAI_SCENE_HPP
