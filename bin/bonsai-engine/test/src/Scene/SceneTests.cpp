#include <gtest/gtest.h>
#include "Scene/Scene.hpp"

BONSAI_COMPONENT_TAG(Tag1);
BONSAI_COMPONENT_TAG(Tag2);

TEST(SceneTests, TestSpawnEntity)
{
    Bonsai::Scene scene{};
    auto const entity = scene.Spawn();
    EXPECT_NE(entity, Bonsai::NullEntity);
    scene.Destroy(entity);
}

TEST(SceneTests, TestAttachComponent)
{
    Bonsai::Scene scene{};
    auto const entity = scene.Spawn();
    scene.AttachComponent<Tag1>(entity);

    EXPECT_NE(entity, Bonsai::NullEntity);
    EXPECT_TRUE(scene.HasComponent<Tag1>(entity));
    EXPECT_NE(scene.GetComponent<Tag1>(entity), nullptr);
    scene.Destroy(entity);
}

TEST(SceneTests, TestRunSystem)
{
    Bonsai::Scene scene{};
    auto const entity1 = scene.Spawn();
    scene.AttachComponent<Tag1>(entity1);
    scene.AttachComponent<Tag2>(entity1);

    auto const entity2 = scene.Spawn();
    scene.AttachComponent<Tag1>(entity2);

    int counter = 0;
    for (auto const& _ : scene.GetView<Tag1, Tag2>()) {
        counter++;
    }

    EXPECT_EQ(counter, 1);
    scene.Destroy(entity2);
    scene.Destroy(entity1);
}
