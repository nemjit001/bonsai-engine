#include <gtest/gtest.h>
#include "Input/InputManager.hpp"

TEST(InputManagerTests, TestKeyJustPressed)
{
    Bonsai::InputManager inputManager{};

    SDL_Event keyEvent{};
    keyEvent.type = SDL_EVENT_KEY_DOWN;
    keyEvent.key.down = true;
    keyEvent.key.scancode = SDL_SCANCODE_SPACE;

    inputManager.HandlePlatformEvent(keyEvent);
    EXPECT_TRUE(inputManager.IsKeyJustPressed(Bonsai::PhysicalKeyCode_Space));

    inputManager.Update();
    inputManager.HandlePlatformEvent(keyEvent);
    EXPECT_FALSE(inputManager.IsKeyJustPressed(Bonsai::PhysicalKeyCode_Space));
}

TEST(InputManagerTests, TestKeyPressed)
{
    Bonsai::InputManager inputManager{};

    SDL_Event keyEvent{};
    keyEvent.type = SDL_EVENT_KEY_DOWN;
    keyEvent.key.down = true;
    keyEvent.key.scancode = SDL_SCANCODE_SPACE;

    inputManager.HandlePlatformEvent(keyEvent);
    EXPECT_TRUE(inputManager.IsKeyPressed(Bonsai::PhysicalKeyCode_Space));

    inputManager.Update();
    inputManager.HandlePlatformEvent(keyEvent);
    EXPECT_TRUE(inputManager.IsKeyPressed(Bonsai::PhysicalKeyCode_Space));
}

TEST(InputManagerTests, TestKeyPressedThenReleased)
{
    Bonsai::InputManager inputManager{};

    SDL_Event keyEvent{};
    keyEvent.type = SDL_EVENT_KEY_DOWN;
    keyEvent.key.down = true;
    keyEvent.key.scancode = SDL_SCANCODE_SPACE;

    inputManager.HandlePlatformEvent(keyEvent);
    EXPECT_TRUE(inputManager.IsKeyPressed(Bonsai::PhysicalKeyCode_Space));

    keyEvent.type = SDL_EVENT_KEY_UP;
    keyEvent.key.down = false;
    keyEvent.key.scancode = SDL_SCANCODE_SPACE;

    inputManager.Update();
    inputManager.HandlePlatformEvent(keyEvent);
    EXPECT_FALSE(inputManager.IsKeyPressed(Bonsai::PhysicalKeyCode_Space));
}

TEST(InputManagerTests, TestButtonJustPressed)
{
    Bonsai::InputManager inputManager{};

    SDL_Event buttonEvent{};
    buttonEvent.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    buttonEvent.button.down = true;
    buttonEvent.button.button = 0;

    inputManager.HandlePlatformEvent(buttonEvent);
    EXPECT_TRUE(inputManager.IsButtonJustPressed(Bonsai::MouseButton_Left));

    inputManager.Update();
    inputManager.HandlePlatformEvent(buttonEvent);
    EXPECT_FALSE(inputManager.IsButtonJustPressed(Bonsai::MouseButton_Left));
}

TEST(InputManagerTests, TestButtonPressed)
{
    Bonsai::InputManager inputManager{};

    SDL_Event buttonEvent{};
    buttonEvent.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    buttonEvent.button.down = true;
    buttonEvent.button.button = 0;

    inputManager.HandlePlatformEvent(buttonEvent);
    EXPECT_TRUE(inputManager.IsButtonPressed(Bonsai::MouseButton_Left));

    inputManager.Update();
    inputManager.HandlePlatformEvent(buttonEvent);
    EXPECT_TRUE(inputManager.IsButtonPressed(Bonsai::MouseButton_Left));
}

TEST(InputManagerTests, TestButtonPressedThenReleased)
{
    Bonsai::InputManager inputManager{};

    SDL_Event buttonEvent{};
    buttonEvent.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    buttonEvent.button.down = true;
    buttonEvent.button.button = 0;

    inputManager.HandlePlatformEvent(buttonEvent);
    EXPECT_TRUE(inputManager.IsButtonPressed(Bonsai::MouseButton_Left));

    buttonEvent.type = SDL_EVENT_MOUSE_BUTTON_UP;
    buttonEvent.button.down = false;
    buttonEvent.button.button = 0;

    inputManager.Update();
    inputManager.HandlePlatformEvent(buttonEvent);
    EXPECT_FALSE(inputManager.IsButtonPressed(Bonsai::MouseButton_Left));
}

TEST(InputManagerTests, TestMouseDeltaProcessing)
{
    Bonsai::InputManager inputManager{};

    SDL_Event motionEvent{};
    motionEvent.type = SDL_EVENT_MOUSE_MOTION;
    motionEvent.motion.xrel = 1.0F;
    motionEvent.motion.yrel = 2.0F;

    inputManager.HandlePlatformEvent(motionEvent);

    float xDelta = 0.0F, yDelta = 0.0F;
    inputManager.GetMouseDelta(xDelta, yDelta);
    EXPECT_FLOAT_EQ(xDelta, 1.0F);
    EXPECT_FLOAT_EQ(yDelta, 2.0F);
}

TEST(InputManagerTests, TestMouseScrollProcessing)
{
    Bonsai::InputManager inputManager{};

    SDL_Event scrollEvent{};
    scrollEvent.type = SDL_EVENT_MOUSE_WHEEL;
    scrollEvent.wheel.x = 0.0F;
    scrollEvent.wheel.y = 2.0F;

    inputManager.HandlePlatformEvent(scrollEvent);
    EXPECT_EQ(inputManager.GetMouseScrollDelta(), 2.0F);
}
