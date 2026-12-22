#include "SceneManager.hpp"

#include <Core/Logger.hpp>

namespace Bonsai
{
    SceneManager::SceneManager(std::unique_ptr<Scene>&& scene)
        :
        _scene(std::move(scene))
    {
        //
    }

    SceneManager::~SceneManager()
    {
        BONSAI_LOG_TRACE("Shutting down SceneManager");
    }

    SceneManager* SceneManager::Create()
    {
        BONSAI_LOG_TRACE("Initializing SceneManager");
        BONSAI_LOG_TRACE("Initialized SceneManager");
        return new SceneManager(std::make_unique<Scene>());
    }
} // namespace Bonsai
