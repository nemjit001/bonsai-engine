#pragma once
#ifndef BONSAI_SERVICE_LOCATOR_HPP
#define BONSAI_SERVICE_LOCATOR_HPP

namespace Bonsai
{
    class AssetManager;
    class RenderManager;
    class SceneManager;

    /// @brief The Services static class allows engine-wide access to engine systems.
    class ServiceLocator
    {
    private:
        ServiceLocator() = default;

    public:
        /// @brief Set the asset manager.
        /// @param assetManager The asset manager.
        static void SetAssetManager(AssetManager* assetManager);

        /// @brief Get the asset manager.
        /// @return The asset manager.
        static AssetManager* GetAssetManager();

        /// @brief Set the render manager.
        /// @param renderManager The render manager.
        static void SetRenderManager(RenderManager* renderManager);

        /// @brief Get the render manager.
        /// @return The render manager.
        static RenderManager* GetRenderManager();

        /// @brief Set the scene manager.
        /// @param sceneManager The scene manager.
        static void SetSceneManager(SceneManager* sceneManager);

        /// @brief Get the scene manager.
        /// @return The scene manager.
        static SceneManager* GetSceneManager();

    private:
        inline static AssetManager* _assetManager = nullptr;
        inline static RenderManager* _renderManager = nullptr;
        inline static SceneManager* _sceneManager = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_SERVICE_LOCATOR_HPP
