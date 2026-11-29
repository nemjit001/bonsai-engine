#pragma once
#ifndef BONSAI_INPUT_MANAGER_HPP
#define BONSAI_INPUT_MANAGER_HPP

#include <cstdint>
#include <SDL3/SDL.h>

namespace Bonsai
{
    /// @brief Mouse buttons enumeration.
    enum MouseButton : uint32_t
    {
        MouseButton_Unknown = 0,
        MouseButton_Left    = 1,
        MouseButton_Middle  = 2,
        MouseButton_Right   = 3,
        MouseButton_4       = 4,    //< forward button
        MouseButton_5       = 5,    //< back button
        MouseButton_Count   = 6,    //< Number of mouse buttons in the enum.
    };

    /// @brief Keyboard physical key code (scan code). Allows for position independent key querying.
    /// This is a subset of the SDL3 SDL_Scancode enum.
    enum PhysicalKeyCode : uint32_t
    {
        PhysicalKeyCode_Unknown = 0,

        PhysicalKeyCode_A = 4,
        PhysicalKeyCode_B = 5,
        PhysicalKeyCode_C = 6,
        PhysicalKeyCode_D = 7,
        PhysicalKeyCode_E = 8,
        PhysicalKeyCode_F = 9,
        PhysicalKeyCode_G = 10,
        PhysicalKeyCode_H = 11,
        PhysicalKeyCode_I = 12,
        PhysicalKeyCode_J = 13,
        PhysicalKeyCode_K = 14,
        PhysicalKeyCode_L = 15,
        PhysicalKeyCode_M = 16,
        PhysicalKeyCode_N = 17,
        PhysicalKeyCode_O = 18,
        PhysicalKeyCode_P = 19,
        PhysicalKeyCode_Q = 20,
        PhysicalKeyCode_R = 21,
        PhysicalKeyCode_S = 22,
        PhysicalKeyCode_T = 23,
        PhysicalKeyCode_U = 24,
        PhysicalKeyCode_V = 25,
        PhysicalKeyCode_W = 26,
        PhysicalKeyCode_X = 27,
        PhysicalKeyCode_Y = 28,
        PhysicalKeyCode_Z = 29,

        PhysicalKeyCode_1 = 30,
        PhysicalKeyCode_2 = 31,
        PhysicalKeyCode_3 = 32,
        PhysicalKeyCode_4 = 33,
        PhysicalKeyCode_5 = 34,
        PhysicalKeyCode_6 = 35,
        PhysicalKeyCode_7 = 36,
        PhysicalKeyCode_8 = 37,
        PhysicalKeyCode_9 = 38,
        PhysicalKeyCode_0 = 39,

        PhysicalKeyCode_Return = 40,
        PhysicalKeyCode_Escape = 41,
        PhysicalKeyCode_Backspace = 42,
        PhysicalKeyCode_Tab = 43,
        PhysicalKeyCode_Space = 44,

        PhysicalKeyCode_Minus = 45,
        PhysicalKeyCode_Equals = 46,
        PhysicalKeyCode_LeftBracket = 47,
        PhysicalKeyCode_RightBracket = 48,
        PhysicalKeyCode_Backslash = 49,
        PhysicalKeyCode_Semicolon = 51,
        PhysicalKeyCode_Apostrophe = 52,
        PhysicalKeyCode_Grave = 53,
        PhysicalKeyCode_NonUS_Hash = 54,
        PhysicalKeyCode_Comma = 55,
        PhysicalKeyCode_Period = 55,
        PhysicalKeyCode_Slash = 56,

        PhysicalKeyCode_CapsLock = 57,

        PhysicalKeyCode_F1 = 58,
        PhysicalKeyCode_F2 = 59,
        PhysicalKeyCode_F3 = 60,
        PhysicalKeyCode_F4 = 61,
        PhysicalKeyCode_F5 = 62,
        PhysicalKeyCode_F6 = 63,
        PhysicalKeyCode_F7 = 64,
        PhysicalKeyCode_F8 = 65,
        PhysicalKeyCode_F9 = 66,
        PhysicalKeyCode_F10 = 67,
        PhysicalKeyCode_F11 = 68,
        PhysicalKeyCode_F12 = 69,

        PhysicalKeyCode_PrintScreen = 70,
        PhysicalKeyCode_ScrolLock = 71,
        PhysicalKeyCode_Pause = 72,
        PhysicalKeyCode_Insert = 73,
        PhysicalKeyCode_Home = 74,
        PhysicalKeyCode_PageUp = 75,
        PhysicalKeyCode_Delete = 76,
        PhysicalKeyCode_End = 77,
        PhysicalKeyCode_PageDown = 78,

        PhysicalKeyCode_Right = 79,
        PhysicalKeyCode_Left = 80,
        PhysicalKeyCode_Down = 81,
        PhysicalKeyCode_Up = 82,

        PhysicalKeyCode_NumLock = 83,

        PhysicalKeyCode_NumPad_Divide = 84,
        PhysicalKeyCode_NumPad_Multiply = 85,
        PhysicalKeyCode_NumPad_Minus = 86,
        PhysicalKeyCode_NumPad_Plus = 87,
        PhysicalKeyCode_NumPad_Enter = 88,
        PhysicalKeyCode_NumPad_1 = 89,
        PhysicalKeyCode_NumPad_2 = 90,
        PhysicalKeyCode_NumPad_3 = 91,
        PhysicalKeyCode_NumPad_4 = 92,
        PhysicalKeyCode_NumPad_5 = 93,
        PhysicalKeyCode_NumPad_6 = 94,
        PhysicalKeyCode_NumPad_7 = 95,
        PhysicalKeyCode_NumPad_8 = 96,
        PhysicalKeyCode_NumPad_9 = 97,
        PhysicalKeyCode_NumPad_0 = 98,
        PhysicalKeyCode_NumPad_Period = 99,

        PhysicalKeyCode_NonUS_BackSlash = 100,

        PhysicalKeyCode_Application = 101,
        PhysicalKeyCode_Power = 102,
        PhysicalKeyCode_NumPad_Equals = 103,

        PhysicalKeyCode_LeftCtrl = 224,
        PhysicalKeyCode_LeftShift = 225,
        PhysicalKeyCode_LeftAlt = 226,
        PhysicalKeyCode_LeftSuper = 227,
        PhysicalKeyCode_RightCtrl = 228,
        PhysicalKeyCode_RightShift = 229,
        PhysicalKeyCode_RightAlt = 230,
        PhysicalKeyCode_RightSuper = 231,

        PhysicalKeyCode_Count = 256,  //< Upper bound for physical key scancodes
    };

    /// @brief Mouse input state.
    struct MouseInputState
    {
        bool isPressed[MouseButton_Count];
        float xDelta;
        float yDelta;
        float scrollDelta;
    };

    /// @brief Keyboard input state.
    struct KeyboardInputState
    {
        bool isPressed[PhysicalKeyCode_Count];
    };

    /// @brief The InputManager manages high level input events.
    class InputManager
    {
    public:
        /// @brief Handle a platform event.
        /// @param event Event to handle.
        void HandlePlatformEvent(SDL_Event const& event);

        /// @brief Update the internal input state buffers.
        /// This should happen BEFORE accumulating new input through InputManager::HandlePlatformEvent().
        void Update();

        /// @brief Check if a physical key is pressed.
        /// @param keyCode Physical key code.
        /// @return Whether the key was pressed.
        bool IsKeyPressed(PhysicalKeyCode keyCode) const;

        /// @brief Check if a physical key is pressed this frame.
        /// @param keyCode Physical key code.
        /// @return Whether the key was pressed this frame.
        bool IsKeyJustPressed(PhysicalKeyCode keyCode) const;

        /// @brief Check if a mouse button is pressed.
        /// @param button Mouse button.
        /// @return Whether the button was pressed.
        bool IsButtonPressed(MouseButton button) const;

        /// @brief Check if a mouse button is pressed this frame.
        /// @param button Mouse button.
        /// @return Whether the button was pressed this frame.
        bool IsButtonJustPressed(MouseButton button) const;

        /// @brief Get the mouse delta for the current frame.
        /// @param xDelta Mouse delta in the horizontal direction.
        /// @param yDelta Mouse delta in the vertical direction.
        void GetMouseDelta(float& xDelta, float& yDelta) const;

        /// @brief Get the vertical mouse scroll delta for the current frame.
        /// @return The vertical mouse scroll delta.
        float GetMouseScrollDelta() const;

    private:
        /// @brief Set the physical key pressed state for the current frame.
        /// @param keyCode Physical key code.
        /// @param isPressed Pressed state.
        void SetKeyState(PhysicalKeyCode keyCode, bool isPressed);

        /// @brief Set the mouse button pressed state for the current frame.
        /// @param button Mouse button.
        /// @param isPressed Pressed state.
        void SetMouseButtonState(MouseButton button, bool isPressed);

        /// @brief Set the mouse delta for the current frame.
        /// @param xDelta Horizontal delta.
        /// @param yDelta Vertical delta.
        void SetMouseDelta(float xDelta, float yDelta);

        /// @brief Set the mouse scroll delta for the current frame.
        /// @param scrollDelta Vertical scroll delta.
        void SetMouseScrollDelta(float scrollDelta);

    private:
        uint32_t _prevInputState = 0;       //< buffer for reading previous input state
        uint32_t _currentInputState = 1;    //< buffer for writing current input state
        KeyboardInputState _keyboardInputState[2] = {};
        MouseInputState _mouseInputState[2] = {};
    };
} // namespace Bonsai

#endif //BONSAI_INPUT_MANAGER_HPP
