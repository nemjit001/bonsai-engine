#include "Application.hpp"

#include <SDL3/SDL.h>
#include <Core/HighResTimer.hpp>
#include <Core/Logger.hpp>
#include "Services/ServiceLocator.hpp"
#include "Systems/InitSystems/CameraInitSystem.hpp"
#include "Systems/TickSystems/CameraControllerSystem.hpp"
#include "Systems/ExtractSystems/SyncRenderWorldSystem.hpp"
#include "Systems/PreRenderSystems/UploadGeometrySystem.hpp"
#include "Systems/PreRenderSystems/UploadMaterialSystem.hpp"
#include "Systems/PreRenderSystems/UploadRenderWorldSystem.hpp"
#include "Systems/PreRenderSystems/UploadTextureSystem.hpp"
#include "Systems/RenderSystems/GeometryRenderSystem.hpp"
#include "Application/FileDropHandler.hpp"

namespace Bonsai
{
    /// @brief Max delta time in seconds to use. Whenever the application hangs this is used as a safe value for time dependent updates.
    static constexpr double MaxDeltaTimeSeconds = 1.0 / 15.0;
    /// @brief Hang time in seconds after which the application is assumed to have encountered a hang.
    static constexpr double ApplicationHangTime = 2.0;
    /// @brief Default window title.
    static constexpr char const* DefaultWindowTitle = "Bonsai Engine";
    /// @brief Default window width in pixels.
    static constexpr uint32_t DefaultWindowWidth = 1280u;
    /// @brief Default window height in pixels.
    static constexpr uint32_t DefaultWindowHeight = 720u;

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

        // Initialize asset manager
        ServiceLocator::SetAssetManager(&_assetManager);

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
        ServiceLocator::SetRenderManager(&_renderManager);

        // Initialize the scene manager
        SPDLOG_TRACE("Initializing SceneManager");
        if (!_sceneManager.Initialize(&_renderManager))
        {
            SPDLOG_ERROR("Failed to initialize SceneManager");
            return false;
        }
        ServiceLocator::SetSceneManager(&_sceneManager);

        // Register ECS systems
        _systemRegistry.AddSystem<Schedule::Init, CameraInitSystem>();
        _systemRegistry.AddSystem<Schedule::Tick, CameraControllerSystem>(&_inputManager);
        _systemRegistry.AddSystem<Schedule::Extract, SyncRenderWorldSystem>(&_renderManager);
        _systemRegistry.AddSystem<Schedule::PreRender, UploadRenderWorldSystem>(&_renderManager);
        _systemRegistry.AddSystem<Schedule::PreRender, UploadMaterialSystem>(&_renderManager);
        _systemRegistry.AddSystem<Schedule::PreRender, UploadGeometrySystem>(&_renderManager);
        _systemRegistry.AddSystem<Schedule::PreRender, UploadTextureSystem>(&_renderManager);
        _systemRegistry.AddSystem<Schedule::Render, GeometryRenderSystem>(&_renderManager);

        // Run init systems once
        _systemRegistry.RunSystems(Schedule::Init, 0.0, _sceneManager.GetActiveScene());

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
        // Tick input manager & pump platform message loop
        _inputManager.Update();
        PumpMessages();

        // Run update systems
        Scene& scene = _sceneManager.GetActiveScene();
        _systemRegistry.RunSystems(Schedule::PreTick, deltaTime, scene);
        _systemRegistry.RunSystems(Schedule::Tick, deltaTime, scene);
        _systemRegistry.RunSystems(Schedule::PostTick, deltaTime, scene);
        _systemRegistry.RunSystems(Schedule::Extract, deltaTime, scene);

        // Render frame
        if (_renderManager.StartFrame())
        {
            // Run render systems
            _systemRegistry.RunSystems(Schedule::PreRender, deltaTime, scene);
            _systemRegistry.RunSystems(Schedule::Render, deltaTime, scene);

            // Render the current frame
            _renderManager.RenderFrame();
        }
    }

    AppResult Application::Run()
    {
        // Initialize application
        if (!Init())
        {
            SPDLOG_CRITICAL("Failed to initialize Bonsai");
            Shutdown();
            return AppResult_BadInit;
        }

        // Enter main loop
        HighResTimer timer{};
        while (_isRunning)
        {
            // Tick timer state
            timer.Tick();

            // Ensure delta time is always positive and application has not encountered a hang
            double deltaTime = std::max(timer.GetDeltaTimeSeconds(), 0.0);
            if (deltaTime >= ApplicationHangTime)
            {
                SPDLOG_WARN("Application hang detected: {} seconds", deltaTime);
                deltaTime = MaxDeltaTimeSeconds;
            }

            // Tick application state
            Tick(deltaTime);
        }

        // Shut down application
        Shutdown();
        return AppResult_Ok;
    }
} // namespace Bonsai
