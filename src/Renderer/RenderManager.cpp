#include "RenderManager.hpp"

#include <Core/Filesystem.hpp>
#include <Core/Logger.hpp>

namespace Bonsai
{
    /// @brief Min number of buffered frames.
    static constexpr uint32_t MinFramesInFlight = 1u;
    /// @brief Max number of buffered frames.
    static constexpr uint32_t MaxFramesInFlight = 3u;

    bool RenderManager::Initialize(RenderManagerInitInfo const& initInfo)
    {
        // Set frames in flight
        _framesInFlight = std::clamp(initInfo.framesInFlight, MinFramesInFlight, MaxFramesInFlight);
        SPDLOG_TRACE("Using {} buffered frames", _framesInFlight);

        // Create a graphics device
        SPDLOG_TRACE("Creating graphics device");
        GraphicsDeviceDesc graphicsDeviceDesc{};
        graphicsDeviceDesc.framesInFlight = _framesInFlight;

        _graphicsDevice = GraphicsDevice::TryCreate(graphicsDeviceDesc);
        if (_graphicsDevice == nullptr)
        {
            SPDLOG_ERROR("Failed to create graphics device");
            return false;
        }

        // Create window
        std::optional<Window> window = CreateWindow(initInfo.defaultWindowTitle, initInfo.defaultWindowWidth, initInfo.defaultWindowHeight);
        if (!window.has_value())
        {
            SPDLOG_ERROR("Failed to create window");
            return false;
        }
        _window = window.value();

        // Initialize upload pool
        if (!_uploadPool.Initialize(_graphicsDevice))
        {
            SPDLOG_ERROR("Failed to initialize upload pool");
            return false;
        }

        return true;
    }

    void RenderManager::Shutdown()
    {
        // Wait for device to be idle
        if (_graphicsDevice != nullptr) {
            _graphicsDevice->WaitForIdle();
        }

        _renderWorld.Clear();
        _geometryCache.Clear();
        _uploadPool.Shutdown();
        DestroyWindow(_window);
        Bonsai::GraphicsDevice::Destroy(_graphicsDevice);
    }
    
    void RenderManager::HandlePlatformEvent(SDL_Event const& event)
    {
        switch (event.type)
        {
        case SDL_EVENT_WINDOW_RESIZED: {
            if (event.window.windowID == _window.platformWindowId)
            {
                Extent2D const extent = GetWindowSize(_window);
                HandleWindowResize(_window, extent);
            }
        } break;
        case SDL_EVENT_WINDOW_MINIMIZED: {
            if (event.window.windowID == _window.platformWindowId) {
                HandleWindowResize(_window, {0, 0});
            }
        } break;
        case SDL_EVENT_WINDOW_RESTORED: {
            if (event.window.windowID == _window.platformWindowId)
            {
                Extent2D const extent = GetWindowSize(_window);
                HandleWindowResize(_window, extent);
            }
        } break;
        default:
            break;
        }
    }

    bool RenderManager::StartFrame()
    {
        // Cannot start a frame fora minimized window
        if (_window.isMinimized) {
            return false;
        }

        GraphicsSwapchain* swapchains[] = { _window.swapchain.Get(), };
        _activeFrame = _graphicsDevice->StartFrame(swapchains, 1);
        _uploadMarker = _uploadPool.GetUploadMarker();
        return _activeFrame != nullptr;
    }

    void RenderManager::RenderFrame()
    {
        _graphicsDevice->SubmitFrame(_activeFrame);
        _uploadPool.FreeToUploadMarker(_uploadMarker);
        _activeFrame = nullptr;
    }
    
    uint32_t RenderManager::GetFramesInFlight() const
    {
        return _framesInFlight;
    }

    FrameId RenderManager::GetActiveFrameId() const
    {
        return _graphicsDevice->GetFrameId(_activeFrame);
    }

    std::optional<Window> RenderManager::CreateWindow(char const* title, uint32_t width, uint32_t height)
    {
        SPDLOG_TRACE("Creating window \"{}\" ({}x{})", title, width, height);
        SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE
            | SDL_WINDOW_HIGH_PIXEL_DENSITY
            | SDL_WINDOW_VULKAN; // TODO(nemjit001): Set based on graphics backend

        SDL_Window* platformWindow = SDL_CreateWindow(title, static_cast<int>(width), static_cast<int>(height), flags);
        if (platformWindow == nullptr) {
            return {};
        }

        GraphicsSwapchainDesc swapchainDesc{};
        swapchainDesc.window = platformWindow;
        swapchainDesc.preferredformat = GraphicsFormat_RGBA8_UNorm_SRGB;
        swapchainDesc.fallbackFormat = GraphicsFormat_BGRA8_UNorm_SRGB;
        swapchainDesc.width = width;
        swapchainDesc.height = height;
        swapchainDesc.syncInterval = 0;
        swapchainDesc.allowTearing = false;

        GraphicsHandle<GraphicsSwapchain> swapchain = _graphicsDevice->CreateSwapchain(swapchainDesc);
        if (!swapchain)
        {
            SDL_DestroyWindow(platformWindow);
            return {};
        }

        Window window{};
        window.isMinimized = false;
        window.platformWindowId = SDL_GetWindowID(platformWindow);
        window.platformWindow = platformWindow;
        window.swapchain = swapchain;

        return window;
    }

    void RenderManager::DestroyWindow(Window& window)
    {
        window.swapchain.Reset();
        SDL_DestroyWindow(window.platformWindow);
    }

    Extent2D RenderManager::GetWindowSize(Window const& window) const
    {
        if (window.platformWindow == nullptr) {
            return { 0u, 0u };
        }

        int width = 0;
        int height = 0;
        SDL_GetWindowSizeInPixels(window.platformWindow, &width, &height);
        return Extent2D{ static_cast<uint32_t>(width), static_cast<uint32_t>(height) };
    }

    void RenderManager::HandleWindowResize(Window& window, Extent2D const& windowSize)
    {
        if (windowSize.width == 0 || windowSize.height == 0)
        {
            window.isMinimized = true;
            return;
        }

        _graphicsDevice->WaitForIdle();
        _graphicsDevice->ResizeSwapchain(window.swapchain.Get(), windowSize.width, windowSize.height);
    }
} // namespace Bonsai
