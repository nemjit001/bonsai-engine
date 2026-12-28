#pragma once
#ifndef BONSAI_APP_EVENT_HPP
#define BONSAI_APP_EVENT_HPP

#include <cstdint>

namespace Bonsai
{
    /// @brief App event types.
    enum AppEventType : uint32_t
    {
        AppEventType_None = 0x00000000,

        /* platform events */
        AppEventType_Platform_Quit = 0x00000100,
        AppEventType_Platform_Window_Shown,
        AppEventType_Platform_Window_Hidden,
        AppEventType_Platform_Window_Exposed,
        AppEventType_Platform_Window_Moved,
        AppEventType_Platform_Window_Resized,
        AppEventType_Platform_Window_Minimized,
        AppEventType_Platform_Window_Maximized,
        AppEventType_Platform_Window_Restored,
    };

    /// @brief App platform event for windows.
    struct AppPlatformWindowEvent
    {
        AppEventType eventType;
        int32_t x;
        int32_t y;
    };

    /// @brief An AppEvent contains application event data.
    union AppEvent
    {
        AppEventType eventType;
        AppPlatformWindowEvent window;
    };
} // namespace Bonsai

#endif //BONSAI_APP_EVENT_HPP
