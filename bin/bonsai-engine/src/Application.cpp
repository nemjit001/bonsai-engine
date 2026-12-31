#include "Application.hpp"

#include <Core/HighResTimer.hpp>
#include <Core/Logger.hpp>
#include "Application/AppEventQueue.hpp"
#include "Assets/AssetManager.hpp"
#include "Platform/PlatformManager.hpp"
#include "Rendering/RenderManager.hpp"
#include "Scene/SceneManager.hpp"
#include "Systems/SystemScheduler.hpp"

namespace Bonsai
{
    /// @brief Max delta time in seconds to use. Whenever the application hangs this is used as a safe value for time dependent updates.
    static constexpr double MaxDeltaTimeSeconds = 1.0 / 15.0;
    /// @brief Hang time in seconds after which the application is assumed to have encountered a hang.
    static constexpr double ApplicationHangTime = 2.0;

    Application::Application() = default;
    Application::~Application() = default;

    bool Application::Init()
    {
        // Initialize default logger
        Bonsai::Logger::SetLogLevel(Bonsai::Logger::DEFAULT_LOG_LEVEL);
        BONSAI_LOG_TRACE("Initialized Logger");

        // Initialize the event queue
        _eventQueue = AppEventQueue::Create();
        if (!_eventQueue)
        {
            BONSAI_LOG_ERROR("Failed to initialize AppEventQueue");
            return false;
        }

        // Initialize the platform manager
        PlatformInitInfo platformInitInfo{};
        platformInitInfo.primaryWindow = PlatformWindow {
            "Bonsai Engine",
            1280,
            720,
            true,
        };

        _platformManager = PlatformManager::Create(_eventQueue.get(), platformInitInfo);
        if (!_platformManager)
        {
            BONSAI_LOG_ERROR("Failed to initialize PlatformManager");
            return false;
        }

        // Initialize the asset manager
        _assetManager = AssetManager::Create();
        if (!_assetManager)
        {
            BONSAI_LOG_ERROR("Failed to initialize the AssetManager");
            return false;
        }

        // Initialize the render manager
        RenderManagerInitializationInfo renderInitInfo{};
        renderInitInfo.framesInFlight = 2u; //< Default to 2 buffered frames :)

        _renderManager = RenderManager::Create(renderInitInfo);
        if (!_renderManager)
        {
            BONSAI_LOG_ERROR("Failed to initialize the RenderManager");
            return false;
        }

        // Initialize the scene manager
        _sceneManager = SceneManager::Create();
        if (!_sceneManager)
        {
            BONSAI_LOG_ERROR("Failed to initialize SceneManager");
            return false;
        }

        // Initialize the system scheduler
        _systemScheduler = SystemScheduler::Create();
        if (!_systemScheduler)
        {
            BONSAI_LOG_ERROR("Failed to initialize SystemScheduler");
            return false;
        }

        // Initialized!
        BONSAI_LOG_INFO("Initialized Bonsai!");
        return true;
    }

    bool Application::Tick(double deltaTime)
    {
        // Process application & platform events
        _eventQueue->ProcessQueuedEvents();
        _platformManager->PumpMessages();

        // Run the update systems on the active scene
        Bonsai::Scene* activeScene = _sceneManager->GetActiveScene();
        if (activeScene != nullptr) {
            _systemScheduler->RunUpdateSystems(*activeScene);
        }   

        // Begin a new frame
        if (_renderManager->BeginFrame())
        {
            // Run the render systems on the active scene
            if (activeScene != nullptr) {
                _systemScheduler->RunRenderSystems(*activeScene);
            }

            _renderManager->RenderFrame();
        }

        return !_eventQueue->ReceivedQuitEvent();
    }

    AppResult Application::Run()
    {
        // Initialize application
        if (!Init())
        {
            BONSAI_LOG_CRITICAL("Failed to initialize Bonsai");
            return AppResult_BadInit;
        }

        // Enter main loop
        HighResTimer timer{};
        for (;;)
        {
            // Tick timer state
            timer.Tick();

            // Ensure delta time is always positive and application has not encountered a hang
            double deltaTime = std::max(timer.GetDeltaTimeSeconds(), 0.0);
            if (deltaTime >= ApplicationHangTime)
            {
                BONSAI_LOG_WARN("Application hang detected: {} seconds", deltaTime);
                deltaTime = MaxDeltaTimeSeconds;
            }

            // Tick application state
            if (!Tick(deltaTime)) {
                break;
            }
        }

        // Finished main loop
        BONSAI_LOG_INFO("Shutting down Bonsai, goodbye!");
        return AppResult_Ok;
    }
} // namespace Bonsai
