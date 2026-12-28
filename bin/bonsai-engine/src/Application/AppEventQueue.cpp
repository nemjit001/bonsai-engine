#include "AppEventQueue.hpp"

#include <Core/Logger.hpp>

namespace Bonsai
{
    std::unique_ptr<AppEventQueue> AppEventQueue::Create()
    {
        BONSAI_LOG_TRACE("Initializing AppEventQueue");

        auto eventQueue = std::unique_ptr<AppEventQueue>(new AppEventQueue());
        eventQueue->RegisterSubsystem(eventQueue.get()); // Register ourselves :)

        BONSAI_LOG_TRACE("Initialized AppEventQueue");
        return eventQueue;
    }

    AppEventQueue::~AppEventQueue()
    {
        BONSAI_LOG_TRACE("Shutting down AppEventQueue");
    }

    void AppEventQueue::ProcessEvent(AppEvent const& event)
    {
        if (event.eventType == AppEventType_Platform_Quit) {
            _receivedQuitEvent = true;
        }
    }

    void AppEventQueue::RegisterSubsystem(AppSubsystem* subsystem)
    {
        if (subsystem == nullptr) {
            return;
        }

        _listeners.push_back(subsystem);
    }

    void AppEventQueue::PushEvent(AppEvent const& event)
    {
        _events.push_back(event);
    }

    bool AppEventQueue::ReceivedQuitEvent() const
    {
        return _receivedQuitEvent;
    }
    
    void AppEventQueue::ProcessQueuedEvents()
    {
        for (auto const& event : _events)
        {
            for (auto const& listener : _listeners)
            {
                if (listener != nullptr) {
                    listener->ProcessEvent(event);
                }
            }
        }

        _events.clear();
    }
} // namespace Bonsai
