#pragma once
#ifndef BONSAI_UPLOAD_MATERIAL_SYSTEM_HPP
#define BONSAI_UPLOAD_MATERIAL_SYSTEM_HPP

#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    class RenderManager;

    class UploadMaterialSystem : public ECSSystem
    {
    public:
        UploadMaterialSystem(RenderManager* renderManager);

        void Run(double deltaTime, Scene& scene) override final;

    private:
        RenderManager* _renderManager = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_UPLOAD_MATERIAL_SYSTEM_HPP
