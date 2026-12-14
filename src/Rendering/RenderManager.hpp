#pragma once
#ifndef BONSAI_RENDER_MANAGER_HPP
#define BONSAI_RENDER_MANAGER_HPP

#include <memory>
#include <optional>
#include <SDL3/SDL.h>
#include <Gfx/BonsaiGraphics.hpp>

namespace Bonsai
{
    class RenderWorld;

    /// @brief Render manager initialization info.
    struct RenderManagerInitInfo
    {
        uint32_t framesInFlight;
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

        /// @brief Wait for the graphics device to be idle.
        void WaitForGpuIdle();

        /// @brief Create a render world using the render manager.
        /// @return A render world.
        std::unique_ptr<RenderWorld> CreateRenderWorld();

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

    private:
        uint32_t _framesInFlight = 0;
        GraphicsDevice* _graphicsDevice = nullptr;
        ShaderCompiler* _shaderCompiler = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_MANAGER_HPP
