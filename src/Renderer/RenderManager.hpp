#pragma once
#ifndef BONSAI_RENDER_MANAGER_HPP
#define BONSAI_RENDER_MANAGER_HPP

#include <optional>
#include <SDL3/SDL.h>
#include <Gfx/BonsaiGraphics.hpp>
#include "Renderer/RenderQueue.hpp"
#include "Renderer/UploadPool.hpp"
#include "Renderer/Storage/GeometryCache.hpp"
#include "Renderer/Storage/MaterialCache.hpp"
#include "Renderer/Storage/RenderWorld.hpp"
#include "Renderer/Storage/ShaderCache.hpp"
#include "Renderer/Storage/TextureCache.hpp"

namespace Bonsai
{
    /// @brief Render manager initialization info.
    struct RenderManagerInitInfo
    {
        char const* defaultWindowTitle;
        uint32_t defaultWindowWidth;
        uint32_t defaultWindowHeight;
        uint32_t framesInFlight;
    };

    /// @brief Window state for the render manager.
    struct Window
    {
        bool isMinimized;
        SDL_WindowID platformWindowId;
        SDL_Window* platformWindow;
        GraphicsHandle<GraphicsSwapchain> swapchain;
    };

    /// @brief The RenderManager manages high level render resource management and frame execution.
    class RenderManager
    {
    public:
        /// @brief Initialize the render manager.
        /// @param initInfo Render manager initialization info.
        /// @return A boolean indicating successful initialization.
        bool Initialize(RenderManagerInitInfo const& initInfo);

        /// @brief Shut down the render manager.
        void Shutdown();

        /// @brief Handle a platform event.
        /// @param event Event to handle.
        void HandlePlatformEvent(SDL_Event const& event);

        /// @brief Start a frame.
        /// @return A boolean indicating successful frame start.
        bool StartFrame();

        /// @brief Record the render commands for the current frame.
        void RenderFrame();

        /// @brief Get the number of frames in flight.
        /// @return The number of buffered frames.
        uint32_t GetFramesInFlight() const;

        /// @brief Get the frame id for the active frame.
        /// @return The frame id for the active frame.
        FrameId GetActiveFrameId() const;

        /// @brief Get the graphics device for the render manager.
        /// @return The stored graphics device.
        GraphicsDevice* GetGraphicsDevice() { return _graphicsDevice; }

        /// @brief Get the shader compiler for the render manager.
        /// @return The stored shader compiler.
        ShaderCompiler* GetShaderCompiler() { return _shaderCompiler; }

        /// @brief Get the window size for the default window.
        /// @return The window size in pixels.
        Extent2D GetWindowSize() const { return GetWindowSize(_renderManagerState->window); }

        /// @brief Get the shader cache.
        /// @return The shader cache.
        ShaderCache& GetShaderCache() { return _renderManagerState->shaderCache; }

        /// @brief Get the resource upload pool.
        /// @return The upload pool.
        UploadPool& GetUploadPool() { return _renderManagerState->uploadPool; }

        /// @brief Get the geometry cache.
        /// @return The geometry cache.
        GeometryCache& GetGeometryCache() { return _renderManagerState->geometryCache; }

        /// @brief Get the texture cache.
        /// @return The texture cache.
        TextureCache& GetTextureCache() { return _renderManagerState->textureCache; }

        /// @brief Get the material cache.
        /// @return The material cache.
        MaterialCache& GetMaterialCache() { return _renderManagerState->materialCache; }

        /// @brief Get the render world.
        /// @return The render world.
        RenderWorld& GetRenderWorld() { return _renderManagerState->renderWorld; }

        /// @brief Get the render queue.
        /// @return The render queue.
        RenderQueue& GetRenderQueue() { return _renderManagerState->renderQueue; }

    private:
        /// @brief Create a window for the render manager.
        /// @param title Window title.
        /// @param width Window width.
        /// @param height Window height.
        /// @return A created window on success.
        std::optional<Window> CreateWindow(char const* title, uint32_t width, uint32_t height);

        /// @brief Destroy a window.
        /// @param window Window to destroy.
        void DestroyWindow(Window& window);

        /// @brief Get the window size for a window.
        /// @param window Window to query the size for.
        /// @return The window size in pixels.
        Extent2D GetWindowSize(Window const& window) const;

        /// @brief Handle a window resize in the render manager.
        /// @param windowSize New window size.
        void HandleWindowResize(Window& window, Extent2D const& windowSize);

    private:
        struct RenderManagerState
        {
            Window window;
            UploadPool uploadPool;
            ShaderCache shaderCache;
            GeometryCache geometryCache;
            TextureCache textureCache;
            MaterialCache materialCache;
            RenderWorld renderWorld;
            RenderQueue renderQueue;
        };

    private:
        uint32_t _framesInFlight = 0;
        GraphicsDevice* _graphicsDevice = nullptr;
        ShaderCompiler* _shaderCompiler = nullptr;
        std::optional<RenderManagerState> _renderManagerState;

        // Transient frame data
        FrameContext* _activeFrame = nullptr;
        UploadMarker _uploadMarker = 0;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_MANAGER_HPP
