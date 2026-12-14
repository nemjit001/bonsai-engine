#pragma once
#ifndef BONSAI_SYNC_RENDER_WORLD_SYSTEM_HPP
#define BONSAI_SYNC_RENDER_WORLD_SYSTEM_HPP

#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    /// @brief The SyncRenderWorldSystem synchronizes the host-side render world with the ECS scene.
    class SyncRenderWorldSystem : public ECSSystem
    {
    public:
        void Run(double deltaTime, Scene& scene) override final;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_WORLD_SYNC_SYSTEM_HPP
