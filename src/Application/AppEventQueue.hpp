#pragma once
#ifndef BONSAI_APP_EVENT_QUEUE_HPP
#define BONSAI_APP_EVENT_QUEUE_HPP

#include <vector>
#include "AppSubsystem.hpp"

namespace Bonsai
{
    class AppEventQueue : AppSubsystem
    {
    private:
        AppEventQueue() = default;

    public:
        ~AppEventQueue() override;

        static AppEventQueue* Create();

        void ProcessEvent(AppEvent const& event) override;
        void Tick() override;

        void RegisterSubsystem(AppSubsystem* subsystem);

        void PushEvent(AppEvent const& event);

        bool ReceivedQuitEvent() const;
        
    protected:
        void ProcessQueuedEvents();

    private:
        bool _receivedQuitEvent = false;
        std::vector<AppSubsystem*> _listeners;
        std::vector<AppEvent> _events;
    };
} // namespace Bonsai

#endif //BONSAI_APP_EVENT_QUEUE_HPP
