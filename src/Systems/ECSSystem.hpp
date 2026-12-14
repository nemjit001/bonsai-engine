#pragma once
#ifndef BONSAI_ECS_SYSTEM_HPP
#define BONSAI_ECS_SYSTEM_HPP

#include "Scene/Scene.hpp"

namespace Bonsai
{
    /// @brief The ECS System interface provides an abstract interface for implementing component behaviour.
    class ECSSystem
    {
    public:
        virtual ~ECSSystem() = default;

        /// @brief Run the ECS system on an EnTT registry.
        /// @param deltaTime Time delta between updates in seconds.
        /// @param scene Scene to run the system on.
        virtual void Run(double deltaTime, Scene& registry) = 0;
    };
} // namespace Bonsai

#endif //BONSAI_ECS_SYSTEM_HPP
