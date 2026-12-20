#pragma once
#ifndef BONSAI_EXTRACT_RENDER_WORLD_SYSTEM_HPP
#define BONSAI_EXTRACT_RENDER_WORLD_SYSTEM_HPP

#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    class RenderManager;

    /// @brief The ExtractRenderWorldSystem synchronises the simulation world and render world.
    class ExtractRenderWorldSystem : public ECSSystem
    {
    public:
        explicit ExtractRenderWorldSystem(RenderManager* renderManager);

        virtual void Run(double deltaTime, Scene& scene) override final;

    private:
        RenderManager* _renderManager = nullptr;
    };
} // namespace Bonsai

#endif //BONSAI_EXTRACT_RENDER_WORLD_SYSTEM_HPP
