#include "SceneManager.hpp"

#include <memory>
#include <Core/Logger.hpp>
#include "Rendering/RenderManager.hpp"

namespace Bonsai
{
    bool SceneManager::Initialize(RenderManager* renderManager)
    {
        if (renderManager == nullptr)
        {
            SPDLOG_ERROR("RenderManager was null!");
            return false;
        }

        // Create render world and set active scene
        _activeScene = Scene(renderManager->CreateRenderWorld());
        return true;
    }

    void SceneManager::Shutdown()
    {
        if (_activeScene.has_value()) {
            _activeScene->Clear();
        }
        
        _activeScene.reset();
    }
} // namespace Bonsai
