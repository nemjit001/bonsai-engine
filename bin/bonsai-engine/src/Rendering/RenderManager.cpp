#include "RenderManager.hpp"

#include <Core/Logger.hpp>

namespace Bonsai
{
    RenderManager::RenderManager(GraphicsDevice* graphicsDevice)
        :
        _graphicsDevice(graphicsDevice)
    {
        //
    }

    RenderManager::~RenderManager()
    {
        BONSAI_LOG_TRACE("Shutting down RenderManager");
        _graphicsDevice->WaitForIdle();
        GraphicsDevice::Destroy(_graphicsDevice);
    }

    std::unique_ptr<RenderManager> RenderManager::Create(RenderManagerInitializationInfo const& initInfo)
    {
        BONSAI_LOG_TRACE("Initializing RenderManager");
        GraphicsDeviceDesc graphicsDeviceDesc{};
        graphicsDeviceDesc.framesInFlight = std::clamp(initInfo.framesInFlight, 0u, 3u);

        GraphicsDevice* graphicsDevice = GraphicsDevice::TryCreate(graphicsDeviceDesc);
        if (!graphicsDevice)
        {
            BONSAI_LOG_ERROR("Failed to create graphics device!");
            return {};
        }

        BONSAI_LOG_TRACE("Initialized RenderManager");
        return std::unique_ptr<RenderManager>(new RenderManager(graphicsDevice));
    }

    RenderHandle<RenderTexture> RenderManager::CreateTexture(AssetHandle<Texture> const& texture)
    {
        return {};
    }

    void RenderManager::DestroyTexture(RenderHandle<RenderTexture> const& texture)
    {
        //
    }

    RenderHandle<RenderMesh> RenderManager::CreateMesh(AssetHandle<Mesh> const& mesh)
    {
        return {};
    }
    
    void RenderManager::DestroyMesh(RenderHandle<RenderMesh> const& mesh)
    {
        //
    }
    
    RenderHandle<RenderMaterial> RenderManager::CreateMaterial(AssetHandle<Material> const& material)
    {
        return {};
    }
    
    void RenderManager::DestroyMaterial(RenderHandle<RenderMaterial> const& material)
    {
        //
    }
    
    RenderHandle<RenderInstance> RenderManager::CreateInstance()
    {
        return {};
    }
    
    void RenderManager::DestroyInstance(RenderHandle<RenderInstance> const& instance)
    {
        //
    }
    
    bool RenderManager::BeginFrame()
    {
        _activeFrame = _graphicsDevice->StartFrame(nullptr, 0);
        if (!_activeFrame) {
            return false;
        }

        return true;
    }

    void RenderManager::RenderFrame()
    {
        _graphicsDevice->SubmitFrame(_activeFrame);
        _activeFrame = nullptr;
    }

    void RenderManager::WaitForGpuIdle()
    {
        _graphicsDevice->WaitForIdle();
    }
} // namespace Bonsai
