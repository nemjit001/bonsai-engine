#pragma once
#ifndef BONSAI_UPLOAD_GEOMETRY_SYSTEM_HPP
#define BONSAI_UPLOAD_GEOMETRY_SYSTEM_HPP

#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    class RenderManager;

    class UploadGeometrySystem : public ECSSystem
    {
    public:
        UploadGeometrySystem(RenderManager* renderManager);

        void Run(double deltaTime, entt::registry& registry) override final;

    private:
        RenderManager* _renderManager = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_UPLOAD_GEOMETRY_SYSTEM_HPP
