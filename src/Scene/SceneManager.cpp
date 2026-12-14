#include "SceneManager.hpp"

namespace Bonsai
{
    bool SceneManager::Initialize()
    {
        // Set active scene
        _activeScene = Scene{};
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
