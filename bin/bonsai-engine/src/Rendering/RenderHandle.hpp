#pragma once
#ifndef BONSAI_RENDER_HANDLE_HPP
#define BONSAI_RENDER_HANDLE_HPP

namespace Bonsai
{
    /// @brief The RenderHandle provides type-safe access to render types.
    template<typename Type>
    struct RenderHandle
    {
        uint32_t id         : 24;
        uint32_t generation : 8;
    };
} // namespace Bonsai

#endif //BONSAI_RENDER_HANDLE_HPP
