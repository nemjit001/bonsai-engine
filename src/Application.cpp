#include "Application.hpp"

#include <Core/HighResTimer.hpp>
#include <Core/Logger.hpp>

namespace Bonsai
{
    /// @brief Max delta time in seconds to use. Whenever the application hangs this is used as a safe value for time dependent updates.
    static constexpr double MaxDeltaTimeSeconds = 1.0 / 15.0;
    /// @brief Hang time in seconds after which the application is assumed to have encountered a hang.
    static constexpr double ApplicationHangTime = 2.0;

    bool Application::Init()
    {
        // Initialize default logger
        spdlog::set_level(Bonsai::Logger::DEFAULT_LOG_LEVEL);
        BONSAI_LOG_TRACE("Initialized Logger");

        // Initialized!
        BONSAI_LOG_INFO("Initialized Bonsai!");
        _isRunning = true;
        return true;
    }

    void Application::Shutdown()
    {
        _isRunning = false;
        BONSAI_LOG_INFO("Shutdown complete, goodbye!");
    }

    void Application::Tick(double deltaTime)
    {
        //
    }

    AppResult Application::Run()
    {
        // Initialize application
        if (!Init())
        {
            BONSAI_LOG_CRITICAL("Failed to initialize Bonsai");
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
                BONSAI_LOG_WARN("Application hang detected: {} seconds", deltaTime);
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
