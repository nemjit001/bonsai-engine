#pragma once
#ifndef BONSAI_APPLICATION_HPP
#define BONSAI_APPLICATION_HPP

#include <memory>

namespace Bonsai
{
    class AppEventQueue;
    class AssetManager;
    class PlatformManager;
    class RenderManager;
    class SceneManager;
    class SystemScheduler;

    /// @brief Enumeration of return codes for the Application class.
    enum AppResult : int
    {
        AppResult_Ok        = 0,
        AppResult_BadInit   = 1,
    };

    /// @brief The Application class manages the application lifecyle.
    class Application
    {
    public:
        Application();
        ~Application();

        Application(Application const&) = delete;
        Application& operator=(Application const&) = delete;

    private:
        /// @brief Initialize the application.
        /// @return `true` on success.
        bool Init();

        /// @brief Tick the application state.
        /// @param deltaTime Time delta between ticks in seconds.
        /// @return `true` if the application should continue.
        bool Tick(double deltaTime);

    public:
        /// @brief Run the application.
        /// @return The application result.
        AppResult Run();

    private:
        std::unique_ptr<AppEventQueue> _eventQueue = nullptr;
        std::unique_ptr<PlatformManager> _platformManager = nullptr;
        std::unique_ptr<AssetManager> _assetManager = nullptr;
        std::unique_ptr<RenderManager> _renderManager = nullptr;
        std::unique_ptr<SceneManager> _sceneManager = nullptr;
        std::unique_ptr<SystemScheduler> _systemScheduler = nullptr;
    };
} // namespace Bonsai


#endif //BONSAI_APPLICATION_HPP
