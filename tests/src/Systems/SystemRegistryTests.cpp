#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "Scene/Scene.hpp"
#include "Systems/SystemRegistry.hpp"

/// @brief Mocks ECS system interface.
class MockSystem : public Bonsai::ECSSystem
{
public:
    MOCK_METHOD(void, Run, (double, entt::registry&), (override));
};

/// @brief Wraps an ECS system.
class ECSSystemWrapper : public Bonsai::ECSSystem
{
public:
    explicit ECSSystemWrapper(Bonsai::ECSSystem* wrappee)
        : _wrappee(wrappee) {}

    void Run(double deltaTime, entt::registry& registry) override
    {
        _wrappee->Run(deltaTime, registry);
    }

private:
    Bonsai::ECSSystem* _wrappee = nullptr;
};

TEST(SystemRegistryTests, TestAddSystem)
{
    // Set up mock system state
    MockSystem mockSystem{};
    EXPECT_CALL(mockSystem, Run(testing::_, testing::_))
        .Times(1);

    // Create a wrapping ECS system to track mock calls
    Bonsai::SystemRegistry systemRegistry{};
    systemRegistry.AddSystem<Bonsai::Schedule::Init, ECSSystemWrapper>(&mockSystem);

    // Run all systems using an empty registry
    Bonsai::Scene emptyScene{};
    systemRegistry.RunSystems(Bonsai::Schedule::Init, 0.0, emptyScene);
}
