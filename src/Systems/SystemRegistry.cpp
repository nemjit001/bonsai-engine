#include "SystemRegistry.hpp"

#include <entt/entt.hpp>

namespace Bonsai
{
    void SystemRegistry::RunSystems(Schedule schedule, double deltaTime, Scene& activeScene) const
    {
        auto const iter = _schedules.find(schedule);
        if (iter == _schedules.end()) {
            return;
        }

        for (auto const& system : iter->second)
        {
            if (system != nullptr) {
                system->Run(deltaTime, activeScene);
            }
        }
    }

    void SystemRegistry::Clear()
    {
        _schedules.clear();
    }
} // namespace Bonsai
