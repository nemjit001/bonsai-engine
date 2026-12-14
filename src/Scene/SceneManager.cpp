#include "SceneManager.hpp"

#include <memory>
#include <Core/Logger.hpp>
#include "Renderer/RenderManager.hpp"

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
        auto renderWorld = std::make_unique<RenderWorld>(renderManager->GetGraphicsDevice(), renderManager->GetFramesInFlight());
        _activeScene = Scene(std::move(renderWorld));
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
