#pragma once
#ifndef BONSAI_SYSTEM_REGISTRY_HPP
#define BONSAI_SYSTEM_REGISTRY_HPP

#include <memory>
#include <unordered_map>
#include <vector>
#include "Scene/Scene.hpp"
#include "Systems/ECSSystem.hpp"

namespace Bonsai
{
    class Scene;

    /// @brief Schedule that systems should run on.
    enum class Schedule : uint32_t
    {
        // Update systems
        Init        = 1,    //< Init systems run once before all other systems.
        PreTick     = 2,    //< Pre-Tick systems run before the Tick systems.
        Tick        = 3,    //< Tick systems run every frame.
        PostTick    = 4,    //< Post-Tick systems run after the Tick systems.
        Extract     = 5,    //< Extract systems run after the Post-Tick systems.

        // Render systems
        PreRender   = 6,    //< Pre-Render systems run before the Render systems.
        Render      = 7,    //< Render systems run every frame.
    };

    /// @brief The SystemRegistry manages a collection of ECS systems and implements
    /// system scheduling.
    class SystemRegistry
    {
    public:
        /// @brief Add an ECS System to the registry.
        /// @param schedule System schedule.
        /// @param args Arguments for the system constructor.
        template<Schedule schedule, typename SystemType, typename... Args>
        void AddSystem(Args&&... args);

        /// @brief Run the registered ECS systems on a registry.
        /// @param schedule System schedule to run.
        /// @param deltaTime Time delta between updates in seconds.
        /// @param registry Registry to run the systems on.
        void RunSystems(Schedule schedule, double deltaTime, Scene& activeScene) const;

        /// @brief Clear all systems from the registry.
        void Clear();

    private:
        std::unordered_map<Schedule, std::vector<std::unique_ptr<ECSSystem>>> _schedules{};
    };

    template<Schedule schedule, typename SystemType, typename... Args>
    void SystemRegistry::AddSystem(Args&&... args)
    {
        static_assert(std::is_base_of_v<ECSSystem, SystemType>, "SystemType must inherit from ECSSystem!");

        // This works since std::unordered_map inserts a new value at a key if it does not yet exist in the map
        _schedules[schedule].emplace_back(std::make_unique<SystemType>(std::forward<Args>(args)...));
    }
} // namespace Bonsai

#endif //BONSAI_SYSTEM_REGISTRY_HPP
