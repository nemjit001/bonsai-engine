#include "InputManager.hpp"

#include <cstring>

namespace Bonsai
{
    void InputManager::HandlePlatformEvent(SDL_Event const& event)
    {
        switch (event.type)
        {
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP: {
            SetKeyState(static_cast<PhysicalKeyCode>(event.key.scancode), event.key.down);
        } break;
        case SDL_EVENT_MOUSE_MOTION: {
            SetMouseDelta(event.motion.xrel, event.motion.yrel);
        } break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            SetMouseButtonState(static_cast<MouseButton>(event.button.button), event.button.down);
        } break;
        case SDL_EVENT_MOUSE_WHEEL: {
            float const direction = event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -1.0F : 1.0F;
            float const scrollDelta = event.wheel.y * direction;
            SetMouseScrollDelta(scrollDelta);
        }
        default:
            break;
        }
    }

    void InputManager::Update()
    {
        _prevInputState = _currentInputState;
        _currentInputState = (_currentInputState + 1) % 2;

        // Clear input states
        _keyboardInputState[_currentInputState] = {};
        _mouseInputState[_currentInputState] = {};

        // Save previous key / button state
        std::memcpy(_keyboardInputState[_currentInputState].isPressed, _keyboardInputState[_prevInputState].isPressed, sizeof(KeyboardInputState::isPressed));
        std::memcpy(_mouseInputState[_currentInputState].isPressed, _mouseInputState[_prevInputState].isPressed, sizeof(MouseInputState::isPressed));
    }

    bool InputManager::IsKeyPressed(PhysicalKeyCode keyCode) const
    {
        return _keyboardInputState[_currentInputState].isPressed[keyCode];
    }

    bool InputManager::IsKeyJustPressed(PhysicalKeyCode keyCode) const
    {
        return _keyboardInputState[_prevInputState].isPressed[keyCode] == false
            && _keyboardInputState[_currentInputState].isPressed[keyCode] == true;
    }

    bool InputManager::IsButtonPressed(MouseButton button) const
    {
        return _mouseInputState[_currentInputState].isPressed[button];
    }

    bool InputManager::IsButtonJustPressed(MouseButton button) const
    {
        return _mouseInputState[_prevInputState].isPressed[button] == false
            && _mouseInputState[_currentInputState].isPressed[button] == true;
    }

    void InputManager::GetMouseDelta(float& xDelta, float& yDelta) const
    {
        xDelta = _mouseInputState[_currentInputState].xDelta;
        yDelta = _mouseInputState[_currentInputState].yDelta;
    }

    float InputManager::GetMouseScrollDelta() const
    {
        return _mouseInputState[_currentInputState].scrollDelta;
    }

    void InputManager::SetKeyState(PhysicalKeyCode keyCode, bool isPressed)
    {
        // Cannot write out of bounds
        if (keyCode >= PhysicalKeyCode_Count) {
            return;
        }

        // Write input state
        KeyboardInputState& inputState = _keyboardInputState[_currentInputState];
        inputState.isPressed[keyCode] = isPressed;
    }

    void InputManager::SetMouseButtonState(MouseButton button, bool isPressed)
    {
        // Cannot write out of bounds
        if (button >= MouseButton_Count) {
            return;
        }

        // Write input state
        MouseInputState& inputState = _mouseInputState[_currentInputState];
        inputState.isPressed[button] = isPressed;
    }

    void InputManager::SetMouseDelta(float xDelta, float yDelta)
    {
        MouseInputState& inputState = _mouseInputState[_currentInputState];
        inputState.xDelta = xDelta;
        inputState.yDelta = yDelta;
    }

    void InputManager::SetMouseScrollDelta(float scrollDelta)
    {
        MouseInputState& inputState = _mouseInputState[_currentInputState];
        inputState.scrollDelta = scrollDelta;
    }
} // namespace Bonsai
