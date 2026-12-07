#include "ServiceLocator.hpp"

namespace Bonsai
{
    void ServiceLocator::SetAssetManager(AssetManager* assetManager)
    {
        if (assetManager != nullptr) {
            _assetManager = assetManager;
        }
    }

    AssetManager* ServiceLocator::GetAssetManager()
    {
        return _assetManager;
    }

    void ServiceLocator::SetRenderManager(RenderManager* renderManager)
    {
        if (renderManager != nullptr) {
            _renderManager = renderManager;
        }
    }

    RenderManager* ServiceLocator::GetRenderManager() {
        return _renderManager;
    }

    void ServiceLocator::SetSceneManager(SceneManager* sceneManager)
    {
        if (sceneManager != nullptr) {
            _sceneManager = sceneManager;
        }
    }
    
    SceneManager* ServiceLocator::GetSceneManager()
    {
        return _sceneManager;
    }
} // namespace Bonsai
