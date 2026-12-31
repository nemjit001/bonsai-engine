#pragma once
#ifndef BONSAI_RENDER_COMPONENT_HPP
#define BONSAI_RENDER_COMPONENT_HPP

namespace Bonsai
{
    class RenderComponent
    {
    public:
        virtual ~RenderComponent() = default;

    protected:
        /// @brief Register render data for the component.
        virtual void RegisterRenderData() = 0;

        /// @brief Remove render data for the component.
        virtual void RemoveRenderData() = 0;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_COMPONENT_HPP
