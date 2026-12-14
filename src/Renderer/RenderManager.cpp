#include "RenderManager.hpp"

#include <Core/Filesystem.hpp>
#include <Core/Logger.hpp>
#include "Renderer/RenderWorld.hpp"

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

        // Set render manager state
        _renderManagerState = RenderManagerState {
            std::move(uploadPool.value()),
            std::move(shaderCache.value()),
            std::move(geometryCache.value()),
            std::move(textureCache.value()),
            std::move(materialCache.value()),
            RenderQueue(),
        };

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
        // Start a new frame
        _activeFrame = _graphicsDevice->StartFrame(nullptr, 0);
        _uploadMarker = _renderManagerState->uploadPool.GetUploadMarker();
        return _activeFrame != nullptr;
    }

    void RenderManager::RenderFrame()
    {
        // End the frame
        _renderManagerState->uploadPool.FreeToUploadMarker(_uploadMarker);
        _graphicsDevice->SubmitFrame(_activeFrame);
        _activeFrame = nullptr;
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
        return _graphicsDevice->GetFrameId(_activeFrame);
    }
} // namespace Bonsai
