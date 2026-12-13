#pragma once
#ifndef BONSAI_ENGINE_UPLOAD_TEXTURE_SYSTEM_HPP
#define BONSAI_ENGINE_UPLOAD_TEXTURE_SYSTEM_HPP

#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    class RenderManager;

    class UploadTextureSystem : public ECSSystem
    {
    public:
        UploadTextureSystem(RenderManager* renderManager);

        void Run(double deltaTime, entt::registry& registry) override;

    private:
        RenderManager* _renderManager = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_ENGINE_UPLOAD_TEXTURE_SYSTEM_HPP
