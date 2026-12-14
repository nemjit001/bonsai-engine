#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "Systems/SystemRegistry.hpp"

class MockScene : public Bonsai::Scene
{
public:
    MockScene() : Bonsai::Scene() {}
    MOCK_METHOD(void, Clear, (), ());
    MOCK_METHOD(entt::registry&, GetRegistry, (), ());
    MOCK_METHOD(Bonsai::RenderWorld&, GetRenderWorld, (), ());
};

/// @brief Mocks ECS system interface.
class MockSystem : public Bonsai::ECSSystem
{
public:
    MOCK_METHOD(void, Run, (double, Bonsai::Scene&), (override));
};

/// @brief Wraps an ECS system.
class ECSSystemWrapper : public Bonsai::ECSSystem
{
public:
    explicit ECSSystemWrapper(Bonsai::ECSSystem* wrappee)
        : _wrappee(wrappee) {}

    void Run(double deltaTime, Bonsai::Scene& scene) override
    {
        _wrappee->Run(deltaTime, scene);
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
    MockScene scene{};
    systemRegistry.RunSystems(Bonsai::Schedule::Init, 0.0, scene);
}
