#include "PlatformManager.hpp"

#include <Core/Logger.hpp>
#include <SDL3/SDL.h>
#include "Application/AppEventQueue.hpp"

namespace Bonsai
{
    struct PlatformManager::Impl
    {
        AppEventQueue* eventQueue = nullptr;
        SDL_Window* primaryWindow = nullptr;
    };

    PlatformManager::PlatformManager(std::unique_ptr<Impl>&& impl)
        :
        _impl(std::move(impl))
    {
        //
    }

    PlatformManager::~PlatformManager()
    {
        BONSAI_LOG_TRACE("Shutting down PlatformManager");
        if (_impl->primaryWindow != nullptr) {
            SDL_DestroyWindow(_impl->primaryWindow);
        }

        SDL_Quit();
    }
    
    PlatformManager* PlatformManager::Create(AppEventQueue* eventQueue, PlatformInitInfo const& initInfo)
    {
        BONSAI_LOG_TRACE("Initializing PlatformManager");

        // Initialize SDL
        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            BONSAI_LOG_ERROR("Failed to initialize SDL!");
            return nullptr;
        }

        // Set up primary window
        SDL_Window* primaryWindow = nullptr;
        if (initInfo.primaryWindow.has_value())
        {
            SDL_WindowFlags windowFlags = 0;
            windowFlags |= SDL_WINDOW_HIGH_PIXEL_DENSITY;
            windowFlags |= SDL_WINDOW_VULKAN; // XXX(nemjit001): This can be removed once Bonsai Gfx no longer depends on SDL3 Vulkan loading
            if (initInfo.primaryWindow->resizable) {
                windowFlags |= SDL_WINDOW_RESIZABLE;
            }

            primaryWindow = SDL_CreateWindow(
                initInfo.primaryWindow->title.data(),
                static_cast<int>(initInfo.primaryWindow->width),
                static_cast<int>(initInfo.primaryWindow->height),
                windowFlags
            );

            if (primaryWindow == nullptr)
            {
                BONSAI_LOG_ERROR("Failed to create primary window!");
                return nullptr;
            }
        }

        // Create platform manager and register with event queue
        auto impl = std::make_unique<PlatformManager::Impl>();
        impl->eventQueue = eventQueue;
        impl->primaryWindow = primaryWindow;

        auto platformManager = new PlatformManager(std::move(impl));
        eventQueue->RegisterSubsystem(platformManager);

        BONSAI_LOG_TRACE("Initialized PlatformManager");
        return platformManager;
    }

    void PlatformManager::Tick()
    {
        PumpMessages();
    }

    void PlatformManager::PumpMessages()
    {
        SDL_Event event{};
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_EVENT_QUIT: {
                AppEvent appEvent{};
                appEvent.eventType = AppEventType_Platform_Quit;
                _impl->eventQueue->PushEvent(appEvent);
            } break;
            case SDL_EVENT_WINDOW_SHOWN: {
                AppEvent appEvent{};
                appEvent.window = AppPlatformWindowEvent {
                    AppEventType_Platform_Window_Shown,
                    event.window.data1,
                    event.window.data2,
                };
                _impl->eventQueue->PushEvent(appEvent);
            } break;
            case SDL_EVENT_WINDOW_HIDDEN: {
                AppEvent appEvent{};
                appEvent.window = AppPlatformWindowEvent {
                    AppEventType_Platform_Window_Hidden,
                    event.window.data1,
                    event.window.data2,
                };
                _impl->eventQueue->PushEvent(appEvent);
            } break;
            case SDL_EVENT_WINDOW_EXPOSED: {
                AppEvent appEvent{};
                appEvent.window = AppPlatformWindowEvent {
                    AppEventType_Platform_Window_Exposed,
                    event.window.data1,
                    event.window.data2,
                };
                _impl->eventQueue->PushEvent(appEvent);
            } break;
            case SDL_EVENT_WINDOW_MOVED: {
                AppEvent appEvent{};
                appEvent.window = AppPlatformWindowEvent {
                    AppEventType_Platform_Window_Moved,
                    event.window.data1,
                    event.window.data2,
                };
                _impl->eventQueue->PushEvent(appEvent);
            } break;
            case SDL_EVENT_WINDOW_RESIZED: {
                AppEvent appEvent{};
                appEvent.window = AppPlatformWindowEvent {
                    AppEventType_Platform_Window_Resized,
                    event.window.data1,
                    event.window.data2,
                };
                _impl->eventQueue->PushEvent(appEvent);
            } break;
            case SDL_EVENT_WINDOW_MINIMIZED: {
                AppEvent appEvent{};
                appEvent.window = AppPlatformWindowEvent {
                    AppEventType_Platform_Window_Minimized,
                    0, /* width */
                    0, /* height */
                };
                _impl->eventQueue->PushEvent(appEvent);
            } break;
            case SDL_EVENT_WINDOW_MAXIMIZED: {
                AppEvent appEvent{};
                appEvent.window = AppPlatformWindowEvent {
                    AppEventType_Platform_Window_Maximized,
                    event.window.data1,
                    event.window.data2,
                };
                _impl->eventQueue->PushEvent(appEvent);
            } break;
            case SDL_EVENT_WINDOW_RESTORED: {
                AppEvent appEvent{};
                appEvent.window = AppPlatformWindowEvent {
                    AppEventType_Platform_Window_Restored,
                    event.window.data1,
                    event.window.data2,
                };
                _impl->eventQueue->PushEvent(appEvent);
            } break;
            }
        }
    }
} // namespace Bonsai
