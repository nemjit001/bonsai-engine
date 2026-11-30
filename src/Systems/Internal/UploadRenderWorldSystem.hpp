#pragma once
#ifndef BONSAI_UPLOAD_RENDER_WORLD_SYSTEM_HPP
#define BONSAI_UPLOAD_RENDER_WORLD_SYSTEM_HPP

#include <Gfx/BonsaiGraphics.hpp>
#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    class RenderManager;
    class RenderWorld;

    class UploadRenderWorldSystem : public ECSSystem
    {
    public:
        UploadRenderWorldSystem(RenderManager* renderManager);
        ~UploadRenderWorldSystem() override;

        void Run(double deltaTime, entt::registry& registry) override final;

    private:
        void UploadGeometry(RenderWorld& renderWorld);

        void UploadSceneData(RenderWorld& renderWorld);

    private:
        /// @brief Increment size for upload buffer reallocations
        static constexpr size_t UploadBufferIncrementSize = 4096;

        RenderManager* _renderManager = nullptr;
        SizedGraphicsBuffer _sceneDataUploadBuffer = {};
    };
} // namespace Bonsai

#endif //BONSAI_UPLOAD_RENDER_WORLD_SYSTEM_HPP
