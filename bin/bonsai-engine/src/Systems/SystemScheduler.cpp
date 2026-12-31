#include "SystemScheduler.hpp"

#include <algorithm>
#include <cassert>
#include <Core/Logger.hpp>

namespace Bonsai
{
    SystemScheduler::SystemScheduler()
    {
        //
    }

    SystemScheduler::~SystemScheduler()
    {
        BONSAI_LOG_TRACE("Shutting down SystemScheduler");
    }

    std::unique_ptr<SystemScheduler> SystemScheduler::Create()
    {
        BONSAI_LOG_TRACE("Initialized SystemScheduler");
        return std::unique_ptr<SystemScheduler>(new SystemScheduler());
    }

    void SystemScheduler::AddSystem(TickPriority const& priority, SystemHandle&& system)
    {
        _systems.emplace_back(ScheduledSystem {
            priority,
            std::move(system),
        });

        PrepareScheduleOrder();
    }

    void SystemScheduler::AddOneShotSystem(SystemHandle&& system)
    {
        _oneShotSystems.emplace_back(std::move(system));
    }

    void SystemScheduler::RunUpdateSystems(Scene& scene) const
    {
        // Run all scheduled systems
        for (auto const& scheduled : _systems)
        {
            assert(scheduled.system != nullptr && "Scheduled system was null!");
            if (scheduled.priority >= TickPriority::StartOfUpdateTicks
                && scheduled.priority < TickPriority::StartOfRenderTicks) {
                scheduled.system->Run(scene);
            }
        }
    }

    void SystemScheduler::RunRenderSystems(Scene& scene) const
    {
        // Run all scheduled systems
        for (auto const& scheduled : _systems)
        {
            assert(scheduled.system != nullptr && "Scheduled system was null!");
            if (scheduled.priority >= TickPriority::StartOfRenderTicks
                && scheduled.priority < TickPriority::EndOfFrame) {
                scheduled.system->Run(scene);
            }
        }
    }

    void SystemScheduler::RunOneShotSystems(Scene& scene)
    {
        // Run all one-shot systems
        for (auto const& system : _oneShotSystems)
        {
            assert(system != nullptr && "One-shot system was null!");
            system->Run(scene);
        }

        // Drain one-shot queue
        _oneShotSystems.clear();
    }

    void SystemScheduler::PrepareScheduleOrder()
    {
        // Sort systems based on priority
        std::sort(_systems.begin(), _systems.end(), [](ScheduledSystem const& lhs, ScheduledSystem const& rhs) {
            return lhs.priority < rhs.priority;
        });
    }
} // namespace Bonsai
