#pragma once
#ifndef BONSAI_SYNC_RENDER_WORLD_SYSTEM_HPP
#define BONSAI_SYNC_RENDER_WORLD_SYSTEM_HPP

#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    class RenderManager;
    class RenderWorld;

    /// @brief The SyncRenderWorldSystem synchronizes the host-side render world with the ECS scene.
    class SyncRenderWorldSystem : public ECSSystem
    {
    public:
        SyncRenderWorldSystem(RenderManager* renderManager);

        void Run(double deltaTime, entt::registry& registry) override final;

    private:
        RenderManager* _renderManager = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_WORLD_SYNC_SYSTEM_HPP
