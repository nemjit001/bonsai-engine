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

        // Create the shader compiler
        _shaderCompiler = ShaderCompiler::TryCreate();
        if (_shaderCompiler == nullptr)
        {
            SPDLOG_ERROR("Failed to create shader compiler");
            return false;
        }

        // Create window
        std::optional<Window> window = CreateWindow(initInfo.defaultWindowTitle, initInfo.defaultWindowWidth, initInfo.defaultWindowHeight);
        if (!window.has_value())
        {
            SPDLOG_ERROR("Failed to create window");
            return false;
        }

        // Create upload pool
        std::optional<UploadPool> uploadPool = UploadPool::Create(_graphicsDevice);
        if (!uploadPool.has_value())
        {
            SPDLOG_ERROR("Failed to create upload pool");
            return false;
        }

        std::optional<ShaderCache> shaderCache = ShaderCache::Create(_graphicsDevice);
        if (!shaderCache.has_value())
        {
            SPDLOG_ERROR("Failed to create shader cache");
            return false;
        }

        // Create geometry cache
        std::optional<GeometryCache> geometryCache = GeometryCache::Create(_graphicsDevice);
        if (!geometryCache.has_value())
        {
            SPDLOG_ERROR("Failed to create geometry cache");
            return false;
        }

        // Create texture cache
        std::optional<TextureCache> textureCache = TextureCache::Create(_graphicsDevice);
        if (!textureCache.has_value())
        {
            SPDLOG_ERROR("Failed to create texture cache");
            return false;
        }

        // Create material cache
        std::optional<MaterialCache> materialCache = MaterialCache::Create(_graphicsDevice);
        if (!materialCache.has_value())
        {
            SPDLOG_ERROR("Failed to create material cache");
            return false;
        }

        // Create render world
        std::optional<RenderWorld> renderWorld = RenderWorld::Create(_graphicsDevice, _framesInFlight);
        if (!renderWorld.has_value())
        {
            SPDLOG_ERROR("Failed to create render world");
            return false;
        }

        // Set render manager state
        _renderManagerState = RenderManagerState {
            std::move(window.value()),
            std::move(uploadPool.value()),
            std::move(shaderCache.value()),
            std::move(geometryCache.value()),
            std::move(textureCache.value()),
            std::move(materialCache.value()),
            std::move(renderWorld.value()),
            RenderQueue(),
        };

        return true;
    }

    void RenderManager::Shutdown()
    {
        // Wait for device to be idle
        if (_graphicsDevice != nullptr) {
            _graphicsDevice->WaitForIdle();
        }

        // Clean up render manager state
        if (_renderManagerState.has_value())
        {
            DestroyWindow(_renderManagerState->window);
            _renderManagerState.reset();
        }
        
        ShaderCompiler::Destroy(_shaderCompiler);
        GraphicsDevice::Destroy(_graphicsDevice);
    }
    
    void RenderManager::HandlePlatformEvent(SDL_Event const& event)
    {
        switch (event.type)
        {
        case SDL_EVENT_WINDOW_RESIZED: {
            Window& window = _renderManagerState->window;
            if (event.window.windowID == window.platformWindowId)
            {
                Extent2D const extent = GetWindowSize(window);
                HandleWindowResize(window, extent);
            }
        } break;
        case SDL_EVENT_WINDOW_MINIMIZED: {
            Window& window = _renderManagerState->window;
            if (event.window.windowID == window.platformWindowId) {
                HandleWindowResize(window, {0, 0});
            }
        } break;
        case SDL_EVENT_WINDOW_RESTORED: {
            Window& window = _renderManagerState->window;
            if (event.window.windowID == window.platformWindowId)
            {
                Extent2D const extent = GetWindowSize(window);
                HandleWindowResize(window, extent);
            }
        } break;
        default:
            break;
        }
    }

    bool RenderManager::StartFrame()
    {
        // Cannot start a frame fora minimized window
        Window const& window = _renderManagerState->window;
        if (window.isMinimized) {
            return false;
        }

        GraphicsSwapchain* swapchains[] = { window.swapchain.Get(), };
        _activeFrame = _graphicsDevice->StartFrame(swapchains, 1);
        _uploadMarker = _renderManagerState->uploadPool.GetUploadMarker();
        return _activeFrame != nullptr;
    }

    void RenderManager::RenderFrame()
    {
        _renderManagerState->uploadPool.FreeToUploadMarker(_uploadMarker);
        _graphicsDevice->SubmitFrame(_activeFrame);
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
