#pragma once
#ifndef BONSAI_APP_EVENT_QUEUE_HPP
#define BONSAI_APP_EVENT_QUEUE_HPP

#include <memory>
#include <vector>
#include "AppSubsystem.hpp"

namespace Bonsai
{
    /// @brief The AppEventQueue handles application events through a pub/sub pattern.
    class AppEventQueue : AppSubsystem
    {
    private:
        AppEventQueue() = default;

    public:
        ~AppEventQueue() override;

        /// @brief Create an AppEventQueue.
        /// @return The new AppEventQueue.
        [[nodiscard]] static std::unique_ptr<AppEventQueue> Create();

        void ProcessEvent(AppEvent const& event) override;

        /// @brief Register a subsystem with the event queue.
        /// @param subsystem Subsystem to register.
        void RegisterSubsystem(AppSubsystem* subsystem);

        /// @brief Push an event to the event queue.
        /// @param event Event to push.
        void PushEvent(AppEvent const& event);

        /// @brief Check if a quit event was received.
        /// @return `true` if a quit event was received.
        [[nodiscard]] bool ReceivedQuitEvent() const;
        
        /// @brief Process and publish all queued events, draining the event queue.
        void ProcessQueuedEvents();

    private:
        bool _receivedQuitEvent = false;
        std::vector<AppSubsystem*> _listeners;
        std::vector<AppEvent> _events;
    };
} // namespace Bonsai

#endif //BONSAI_APP_EVENT_QUEUE_HPP
