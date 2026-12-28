#pragma once
#ifndef BONSAI_SYSTEM_SCHEDULER_HPP
#define BONSAI_SYSTEM_SCHEDULER_HPP

#include <cstdint>
#include <memory>
#include <vector>
#include "Application/AppSubsystem.hpp"
#include "Systems/System.hpp"

namespace Bonsai
{
    /// @brief System tick priorities.
    enum class TickPriority : uint32_t
    {
        PreUpdate   = 0x00001000,
        Update      = 0x00002000,
        PostUpdate  = 0x00003000,
        Extract     = 0x00004000,
        PreRender   = 0x00005000,
        Render      = 0x00006000,
        PostRender  = 0x00007000,
    };

    /// @brief The SystemScheduler provides scheduling behaviour for Bonsai ECS systems.
    class SystemScheduler : public AppSubsystem
    {
    public:
        using SystemHandle = std::unique_ptr<System>;

    private:
        SystemScheduler();

    public:
        ~SystemScheduler() override;

        /// @brief Create a SystemScheduler.
        /// @return The new SystemScheduler.
        [[nodiscard]] static std::unique_ptr<SystemScheduler> Create();

        /// @brief Add a system to the scheduler.
        /// @param priority System tick priority.
        /// @param system System handle.
        void AddSystem(TickPriority const& priority, SystemHandle&& system);

        /// @brief Add a one-shot system to the scheduler.
        /// @param system System handle.
        void AddOneShotSystem(SystemHandle&& system);

        /// @brief Run all systems on their specified schedules.
        /// @param scene Scene to run systems on.
        void RunSystems(Scene& scene) const;

        /// @brief Run all queued one-shot systems.
        /// @param scene Scene to run one-shot systems on.
        void RunOneShotSystems(Scene& scene);

    private:
        /// @brief Prepare the system schedule order.
        void PrepareScheduleOrder();

    private:
        /// @brief Scheduled system metadata.
        struct ScheduledSystem
        {
            TickPriority priority;
            SystemHandle system;
        };

        std::vector<ScheduledSystem> _systems;
        std::vector<SystemHandle> _oneShotSystems;
    };
} // namespace Bonsai

#endif //BONSAI_SYSTEM_SCHEDULER_HPP
