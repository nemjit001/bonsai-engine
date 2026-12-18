#pragma once
#ifndef BONSAI_APPLICATION_HPP
#define BONSAI_APPLICATION_HPP

#include "Assets/AssetManager.hpp"
#include "Input/InputManager.hpp"
#include "Platform/PlatformManager.hpp"
#include "Rendering/RenderManager.hpp"
#include "Scene/SceneManager.hpp"
#include "Systems/SystemRegistry.hpp"

namespace Bonsai
{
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

        /// @brief Pump the platform message loop.
        void PumpMessages();
        
        /// @brief Handle a platform event in the application.
        /// @param event 
        void HandlePlatformEvent(SDL_Event const& event);

        /// @brief Tick the application state.
        /// @param deltaTime Time delta between ticks in seconds.
        void Tick(double deltaTime);

    public:
        /// @brief Run the application.
        /// @return The application result.
        AppResult Run();

    private:
        bool _isRunning = false;
        PlatformManager _platformManager{};
        AssetManager _assetManager{};
        InputManager _inputManager{};
        SceneManager _sceneManager{};
        RenderManager _renderManager{};
        SystemRegistry _systemRegistry{};
    };
} // namespace Bonsai


#endif //BONSAI_APPLICATION_HPP
