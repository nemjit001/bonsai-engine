#pragma once
#ifndef BONSAI_RENDER_SYSTEM_HPP
#define BONSAI_RENDER_SYSTEM_HPP

#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    class RenderManager;

    /// @brief The GeometryRenderSystem records high level geometry draws.
    class GeometryRenderSystem : public ECSSystem
    {
    public:
        explicit GeometryRenderSystem(RenderManager* renderManager);

        virtual void Run(double deltaTime, Scene& scene) override final;

    private:
        RenderManager* _renderManager = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_SYSTEM_HPP
