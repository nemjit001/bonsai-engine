#pragma once
#ifndef BONSAI_SCENE_MANAGER_HPP
#define BONSAI_SCENE_MANAGER_HPP

#include <optional>
#include "Scene/Scene.hpp"

namespace Bonsai
{
    class RenderManager;

    /// @brief The SceneManager manages the active scene and the ECS SystemRegistry.
    class SceneManager
    {
    public:
        /// @brief Initialize the scene manager.
        /// @param renderManager Render manager to use for initialization.
        /// @return A boolean indicating success.
        bool Initialize(RenderManager* renderManager);

        /// @brief Shut down the scene manager.
        void Shutdown();

        /// @brief Get the active scene from the scene manager.
        /// @return The active scene.
        Scene& GetActiveScene() { return _activeScene.value(); }

        /// @brief Get the active scene from the scene manager.
        /// @return The active scene.
        Scene const& GetActiveScene() const { return _activeScene.value(); }

    private:
        std::optional<Scene> _activeScene = {};
    };
} // namespace Bonsai

#endif //BONSAI_SCENE_MANAGER_HPP
