#pragma once
#ifndef BONSAI_PLATFORM_MANAGER_HPP
#define BONSAI_PLATFORM_MANAGER_HPP

#include <cstdint>

namespace Bonsai
{
    using WindowId = uint32_t;

    /// @brief Enumeration of window creation flags.
    enum WindowFlagBits : uint32_t
    {
        WindowFlag_None             = 0x00000000,
        WindowFlag_FullScreen       = 0x00000001,
        WindowFlag_Borderless       = 0x00000002,
        WindowFlag_Resizable        = 0x00000004,
        WindowFlag_HighPixelDensity = 0x00000008,
    };
    using WindowFlags = uint32_t;

    /// @brief The Window class represents a platform window resource. It can only be created or destroyed through the PlatformManager.
    class Window
    {
    public:
        Window() = default;

    protected:
        virtual ~Window() = default;

    public:
        Window(Window const&) = delete;
        Window& operator=(Window const&) = delete;

        /// @brief Get the platform window id.
        /// @return The platform window id.
        virtual WindowId GetWindowId() const = 0;
        
        /// @brief Get the window size in pixels.
        /// @param outWidth Output width.
        /// @param outHeight Output height.
        virtual void GetWindowSize(uint32_t& outWidth, uint32_t& outHeight) const = 0;
    };

    /// @brief The PlatforManager provides a simplified platform API.
    class PlatformManager
    {
    public:
        /// @brief Intialize the paltform manager.
        /// @return A boolean indicating success.
        bool Initialize();

        /// @brief Shut down the platform manager.
        void Shutdown();

        /// @brief Create a platform window.
        /// @param title Window title.
        /// @param width Window width.
        /// @param height Window height.
        /// @param windowFlags Window creation flags.
        /// @return The new window.
        Window* CreateWindow(char const* title, uint32_t width, uint32_t height, WindowFlags windowFlags);

        /// @brief Destroy a platform window.
        /// @param window Window to destroy.
        void DestroyWindow(Window const* window);
    };
} // namespace Bonsai

#endif //BONSAI_PLATFORM_MANAGER_HPP
