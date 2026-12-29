#pragma once
#ifndef BONSAI_SCENE_MANAGER_HPP
#define BONSAI_SCENE_MANAGER_HPP

#include <memory>
#include "Application/AppSubsystem.hpp"
#include "Scene/Scene.hpp"

namespace Bonsai
{
    /// @brief The SceneManager provides scene tracking for Bonsai.
    class SceneManager : public AppSubsystem
    {
    private:
        SceneManager(std::unique_ptr<Scene>&& scene);

    public:
        ~SceneManager() override;

        /// @brief Create a SceneManager.
        /// @return The new SceneManager.
        [[nodiscard]] static std::unique_ptr<SceneManager> Create();

        /// @brief Get the active scene.
        /// @return The active scene.
        Scene* GetActiveScene() { return _scene.get(); }

        /// @brief Get the active scene.
        /// @return The active scene.
        Scene const* GetActiveScene() const { return _scene.get(); }

    private:
        std::unique_ptr<Scene> _scene = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_SCENE_MANAGER_HPP
