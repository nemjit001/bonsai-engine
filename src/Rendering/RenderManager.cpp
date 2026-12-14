#include "RenderManager.hpp"

#include <Core/Filesystem.hpp>
#include <Core/Logger.hpp>
#include "Rendering/RenderWorld.hpp"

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

        return true;
    }

    void RenderManager::Shutdown()
    {
        WaitForGpuIdle();
        ShaderCompiler::Destroy(_shaderCompiler);
        GraphicsDevice::Destroy(_graphicsDevice);
    }
    
    void RenderManager::HandlePlatformEvent(SDL_Event const& event)
    {
        //
    }

    bool RenderManager::StartFrame()
    {
        return false;
    }

    void RenderManager::RenderFrame()
    {
        //
    }

    void RenderManager::WaitForGpuIdle()
    {
        if (_graphicsDevice != nullptr) {
            _graphicsDevice->WaitForIdle();
        }
    }

    std::unique_ptr<RenderWorld> RenderManager::CreateRenderWorld()
    {
        return std::make_unique<RenderWorld>(_graphicsDevice, _framesInFlight);
    }
    
    uint32_t RenderManager::GetFramesInFlight() const
    {
        return _framesInFlight;
    }

    FrameId RenderManager::GetActiveFrameId() const
    {
        return 0;
    }
} // namespace Bonsai
