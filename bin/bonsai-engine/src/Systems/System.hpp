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

        /// @brief Run the system on the given scene.
        /// @param scene Scene to update using the system.
        virtual void Run(Scene& scene) = 0;
    };
} // namespace Bonsai

#endif //BONSAI_SYSTEM_HPP
