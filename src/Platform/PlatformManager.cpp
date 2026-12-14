#include "PlatformManager.hpp"

#include <SDL3/SDL.h>
#include <Core/PlatformDefines.hpp>

namespace Bonsai
{
    struct SDLPlatformWindow : public Window
    {
    public:
        SDLPlatformWindow(SDL_Window* window)
            : _window(window) {}

        ~SDLPlatformWindow() override
        {
            SDL_DestroyWindow(_window);
        }

        WindowId GetWindowId() const override final
        {
            return SDL_GetWindowID(_window);
        }

        void GetWindowSize(uint32_t& outWidth, uint32_t& outHeight) const override final
        {
            int width = 0;
            int height = 0;
            SDL_GetWindowSizeInPixels(_window, &width, &height);
            outWidth = static_cast<uint32_t>(width);
            outHeight = static_cast<uint32_t>(height);
        }

    private:
        SDL_Window* _window = nullptr;
    };

    bool PlatformManager::Initialize()
    {
        return SDL_Init(SDL_INIT_VIDEO);
    }

    void PlatformManager::Shutdown()
    {
        SDL_Quit();
    }

    Window* PlatformManager::CreateWindow(char const* title, uint32_t width, uint32_t height, WindowFlags windowFlags)
    {
        SDL_WindowFlags sdlWindowFlags = 0;
        if ((windowFlags & WindowFlag_FullScreen) != 0) {
            sdlWindowFlags |= SDL_WINDOW_FULLSCREEN;
        }
        if ((windowFlags & WindowFlag_Borderless) != 0) {
            sdlWindowFlags |= SDL_WINDOW_BORDERLESS;
        }
        if ((windowFlags & WindowFlag_Resizable) != 0) {
            sdlWindowFlags |= SDL_WINDOW_RESIZABLE;
        }
        if ((windowFlags & WindowFlag_HighPixelDensity) != 0) {
            sdlWindowFlags |= SDL_WINDOW_HIGH_PIXEL_DENSITY;
        }

    #if     BONSAI_PLATFORM_WINDOWS || BONSAI_PLATFORM_LINUX
        // Enable Vulkan for SDL windows
        // XXX(nemjit001): The setting of this flag can be removed once Bonsai::Gfx no longer depends on SDL3
        sdlWindowFlags |= SDL_WINDOW_VULKAN;
    #endif  // BONSAI_PLATFORM_WINDOWS || BONSAI_PLATFORM_LINUX

        SDL_Window* window = SDL_CreateWindow(title, width, height, sdlWindowFlags);
        if (window == nullptr) {
            return nullptr;
        }

        return new SDLPlatformWindow(window);
    }

    void PlatformManager::DestroyWindow(Window const* window)
    {
        auto const platformWindow = static_cast<SDLPlatformWindow const*>(window);
        delete platformWindow;
    }
} // namespace Bonsai
