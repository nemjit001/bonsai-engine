#include "Application.hpp"

#include <SDL3/SDL.h>
#include <Core/Logger.hpp>
#include "Systems/Internal/CameraControllerSystem.hpp"
#include "Systems/Internal/CameraInitSystem.hpp"
#include "Systems/Internal/GeometryRenderSystem.hpp"
#include "Systems/Internal/SyncRenderWorldSystem.hpp"
#include "Systems/Internal/UploadRenderWorldSystem.hpp"
#include "Application/FileDropHandler.hpp"

namespace Bonsai
{
    static constexpr char const*    DefaultWindowTitle  = "Bonsai Engine";
    static constexpr uint32_t       DefaultWindowWidth  = 1280u;
    static constexpr uint32_t       DefaultWindowHeight = 720u;

    bool Application::Init()
    {
        // Initialize default logger
        spdlog::set_level(Bonsai::Logger::DEFAULT_LOG_LEVEL);
        SPDLOG_TRACE("Initialized Logger");

        // Initialize SDL
        SPDLOG_TRACE("Initializing SDL");
        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            SPDLOG_ERROR("Failed to initialize SDL");
            return false;
        }

        // Initialize render manager
        SPDLOG_TRACE("Initializing RenderManager");
        RenderManagerInitInfo renderManagerInitInfo{};
        renderManagerInitInfo.defaultWindowTitle = DefaultWindowTitle;
        renderManagerInitInfo.defaultWindowWidth = DefaultWindowWidth;
        renderManagerInitInfo.defaultWindowHeight = DefaultWindowHeight;
        renderManagerInitInfo.framesInFlight = 2u; // Default to double buffering

        if (!_renderManager.Initialize(renderManagerInitInfo))
        {
            SPDLOG_ERROR("Failed to initialize RenderManager");
            return false;
        }

        // Initialize the scene manager
        SPDLOG_TRACE("Initializing SceneManager");
        if (!_sceneManager.Initialize())
        {
            SPDLOG_ERROR("Failed to initialize SceneManager");
            return false;
        }

        // Register ECS systems
        _systemRegistry.AddSystem<CameraInitSystem>();
        _systemRegistry.AddSystem<CameraControllerSystem>(&_inputManager);
        _systemRegistry.AddSystem<SyncRenderWorldSystem>(&_renderManager);
        _systemRegistry.AddSystem<UploadRenderWorldSystem>(&_renderManager);
        _systemRegistry.AddSystem<GeometryRenderSystem>(&_renderManager);

        // Initialized!
        SPDLOG_INFO("Initialized Bonsai!");
        _isRunning = true;
        return true;
    }

    void Application::Shutdown()
    {
        _isRunning = false;
        _systemRegistry.Clear();
        _sceneManager.Shutdown();
        _renderManager.Shutdown();
        SDL_Quit();
        SPDLOG_INFO("Shutdown complete, goodbye!");
    }

    void Application::PumpMessages()
    {
        SDL_Event event{};
        while (SDL_PollEvent(&event))
        {
            HandlePlatformEvent(event);
            _inputManager.HandlePlatformEvent(event);
            _renderManager.HandlePlatformEvent(event);
        }
    }

    void Application::HandlePlatformEvent(SDL_Event const& event)
    {
        // Handle quit event
        if (event.type == SDL_EVENT_QUIT) {
            _isRunning = false;
        }
        else if (event.type == SDL_EVENT_DROP_FILE)
        {
            Filesystem::Path const droppedFile{event.drop.data};
            SPDLOG_TRACE("Received dropped file: {}", droppedFile.string());
            FileDropHandler::HandleDroppedFile(droppedFile, _assetManager, _sceneManager);
        }
    }

    void Application::Tick(double deltaTime)
    {
        // Update input state buffers
        _inputManager.Update();

        // Pump platform message loop
        PumpMessages();

        // Start a new frame
        if (!_renderManager.StartFrame()) {
            return;
        }

        // Tick the scene using the system registry
        Scene& scene = _sceneManager.GetActiveScene();
        scene.Tick(deltaTime, _systemRegistry);

        // Render the current frame
        _renderManager.RenderFrame();
    }

    AppResult Application::Run()
    {
        // Initialize application
        if (!Init()) {
            return AppResult_BadInit;
        }

        // Enter main loop
        while (_isRunning)
        {
            // Tick application state
            Tick(0.001);
        }

        // Shut down application
        Shutdown();
        return AppResult_Ok;
    }
} // namespace Bonsai
