#pragma once
#ifndef BONSAI_APPLICATION_HPP
#define BONSAI_APPLICATION_HPP

namespace Bonsai
{
    class AppEventQueue;
    class AssetManager;
    class PlatformManager;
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
    private:
        /// @brief Initialize the application.
        /// @return `true` on success.
        bool Init();

        /// @brief Shut down the application.
        void Shutdown();

        /// @brief Tick the application state.
        /// @param deltaTime Time delta between ticks in seconds.
        /// @return `true` if the application should continue.
        bool Tick(double deltaTime);

    public:
        /// @brief Run the application.
        /// @return The application result.
        AppResult Run();

    private:
        AppEventQueue* _eventQueue = nullptr;
        PlatformManager* _platformManager = nullptr;
        AssetManager* _assetManager = nullptr;
        SceneManager* _sceneManager = nullptr;
        SystemScheduler* _systemScheduler = nullptr;
    };
} // namespace Bonsai


#endif //BONSAI_APPLICATION_HPP
