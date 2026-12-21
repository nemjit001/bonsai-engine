#pragma once
#ifndef BONSAI_APP_SUBSYSTEM_HPP
#define BONSAI_APP_SUBSYSTEM_HPP

#include "Application/AppEvent.hpp"

namespace Bonsai
{
    /// @brief The AppSubsystem interface provides behaviour for distinct application systems.
    class AppSubsystem
    {
    public:
        AppSubsystem() = default;
        virtual ~AppSubsystem() = default;

        AppSubsystem(AppSubsystem const&) = delete;
        AppSubsystem& operator=(AppSubsystem const&) = delete;

        /// @brief Process an app event in the subsystem.
        /// @param event App event to process.
        virtual void ProcessEvent(AppEvent const&) {};
        
        /// @brief Tick the subsystem state.
        virtual void Tick() {};
    };
} // namespace Bonsai

#endif //BONSAI_APP_SUBSYSTEM_HPP
