#pragma once
#ifndef BONSAI_PLATFORM_MANAGER_HPP
#define BONSAI_PLATFORM_MANAGER_HPP

#include <memory>
#include <optional>
#include <string_view>
#include "Application/AppSubsystem.hpp"

namespace Bonsai
{
    class AppEventQueue;

    /// @brief Platform window description.
    struct PlatformWindow
    {
        std::string_view title  = "Window";
        uint32_t width          = 1280;
        uint32_t height         = 720;
        bool resizable          = false;
    };

    /// @brief Platform manager initialization info.
    struct PlatformInitInfo
    {
        std::optional<PlatformWindow> primaryWindow;
    };

    /// @brief The PlatformManager provides basic platform hooks for Bonsai.
    class PlatformManager : public AppSubsystem
    {
    private:
        struct Impl;

        PlatformManager(std::unique_ptr<Impl>&& impl);

    public:
        ~PlatformManager() override;
        
        /// @brief Create a PlatformManager.
        /// @param eventQueue Event queue to use for application event publishing.
        /// @param initInfo Initialization info for the platform manager.
        /// @return The new platform manager.
        static PlatformManager* Create(AppEventQueue* eventQueue, PlatformInitInfo const& initInfo);

        void Tick() override;

    protected:
        /// @brief Pump the platform message loop.
        void PumpMessages();

    private:
        std::unique_ptr<Impl> _impl = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_PLATFORM_MANAGER_HPP
