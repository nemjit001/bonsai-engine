#pragma once
#ifndef BONSAI_UPLOAD_RENDER_WORLD_SYSTEM_HPP
#define BONSAI_UPLOAD_RENDER_WORLD_SYSTEM_HPP

#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    class RenderManager;
    class RenderWorld;

    class UploadRenderWorldSystem : public ECSSystem
    {
    public:
        UploadRenderWorldSystem(RenderManager* renderManager);

        void Run(double deltaTime, entt::registry& registry) override final;

    private:
        RenderManager* _renderManager = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_UPLOAD_RENDER_WORLD_SYSTEM_HPP
