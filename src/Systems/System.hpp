#pragma once
#ifndef BONSAI_SYSTEM_HPP
#define BONSAI_SYSTEM_HPP

namespace Bonsai
{
    class Scene;

    /// @brief The System interface provides ECS system behaviour.
    class System
    {
    public:
        virtual ~System() = default;

        virtual void Run(Scene& scene) = 0;
    };
} // namespace Bonsai

#endif //BONSAI_SYSTEM_HPP
