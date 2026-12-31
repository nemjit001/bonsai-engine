#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "Scene/Scene.hpp"
#include "Systems/SystemScheduler.hpp"

class MockSystem : public Bonsai::System
{
public:
    MOCK_METHOD(void, Run, (Bonsai::Scene&), (override));
};

class SystemSchedulerTests : public testing::Test
{
public:
    virtual void SetUp() override
    {
        _scheduler = Bonsai::SystemScheduler::Create();
        ASSERT_NE(_scheduler, nullptr);
    }

    virtual void TearDown() override
    {
        _scheduler.reset();
    }

protected:
    std::unique_ptr<Bonsai::SystemScheduler> _scheduler = nullptr;
};

TEST_F(SystemSchedulerTests, TestScheduleSystem)
{
    auto mockSystem = std::make_unique<MockSystem>();
    EXPECT_CALL(*mockSystem, Run(testing::_))
        .Times(1);

    _scheduler->AddSystem(Bonsai::TickPriority::Update, std::move(mockSystem));

    Bonsai::Scene scene{};
    _scheduler->RunUpdateSystems(scene);
}

TEST_F(SystemSchedulerTests, TestScheduleMultipleSystems)
{
    auto updateSystem = std::make_unique<MockSystem>();
    EXPECT_CALL(*updateSystem, Run(testing::_))
        .Times(1);

    auto renderSystem = std::make_unique<MockSystem>();
    EXPECT_CALL(*renderSystem, Run(testing::_))
        .Times(1);

    _scheduler->AddSystem(Bonsai::TickPriority::Update, std::move(updateSystem));
    _scheduler->AddSystem(Bonsai::TickPriority::Render, std::move(renderSystem));

    Bonsai::Scene scene{};
    _scheduler->RunUpdateSystems(scene);
    _scheduler->RunRenderSystems(scene);
}

TEST_F(SystemSchedulerTests, TestOneShotSystem)
{
    auto mockSystem = std::make_unique<MockSystem>();
    EXPECT_CALL(*mockSystem, Run(testing::_))
        .Times(1);

    _scheduler->AddOneShotSystem(std::move(mockSystem));

    Bonsai::Scene scene{};
    _scheduler->RunOneShotSystems(scene);
    _scheduler->RunOneShotSystems(scene);
}
