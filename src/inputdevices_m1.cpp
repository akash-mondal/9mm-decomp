#include "game/inputdevices.h"
#include "glitch/SEvent.h"
#include "game/Application.h"
#include "game/GlobalEventManager.h"
#include "game/TouchScreenMacOSX.h"
#include "game/EvJoystick.h"
#include "game/EvKeyboard.h"
#include "game/EvMouseButton.h"
#include "game/EvMouseMove.h"
#include "game/EvMouseWheel.h"
#include <stdio.h>

bool inputdevices::onEvent(const glitch::SEvent &event)
{
    switch (event.m_unk_0) {
    case 2: {
        int keyCode = event.m_key;
        if (keyCode == 0xa0 || keyCode == 0xa1)
            keyCode = 0x10;
        else if (keyCode == 0xa2 || keyCode == 0xa3)
            keyCode = 0x11;
        else if (keyCode == 0xa4 || keyCode == 0xa5)
            keyCode = 0x12;
        else if (keyCode == 3)
            keyCode = 0x0d;

        EvKeyboard keyboardEvent;
        keyboardEvent.m_unk_4 = EVENT_KEYBOARD;
        keyboardEvent.m_char = event.m_keyChar;
        keyboardEvent.m_keycode = keyCode;
        keyboardEvent.m_pressed = event.m_isKeyPressed;
        keyboardEvent.m_isShift = event.m_isShift;
        keyboardEvent.m_isControl = event.m_isControl;
        keyboardEvent.m_unk_13 = false;

        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->raiseSync(keyboardEvent);
        return true;
    }
    case 1: {
        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        if (!GlobalEventManager::Singleton)
            return false;

        if (!TouchScreenMacOSX::Singleton[0]) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "../../src/IO/TouchScreen/TouchScreenMacOSX.h");
        }
        if (TouchScreenMacOSX::Singleton[0])
            TouchScreenMacOSX::Singleton[0]->onEvent(event);

        unsigned int mouseEvent = event.m_mouseEvent;
        switch (mouseEvent) {
        case 0:
        case 3: {
            EvMouseButton mouseButtonEvent;
            mouseButtonEvent.m_unk_4 = EVENT_MOUSE_BUTTON;
            mouseButtonEvent.m_button = 0;
            mouseButtonEvent.m_isPressed = mouseEvent == 0;
            mouseButtonEvent.m_x = event.m_mouseX;
            mouseButtonEvent.m_y = event.m_mouseY;

            if (!GlobalEventManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                       "../../src/Gameplay/Core/EventsManager/EventManager.h");
            }
            GlobalEventManager::Singleton->raiseSync(mouseButtonEvent);

            Application::GetInstance()->m_iguiElement =
                static_cast<int>(static_cast<float>(event.m_mouseX));
            Application::GetInstance()->m_cguiModalScreen =
                static_cast<int>(static_cast<float>(event.m_mouseY));
            Application::GetInstance()->m_unk_AC = mouseEvent == 0;
            break;
        }
        case 1:
        case 4: {
            EvMouseButton mouseButtonEvent;
            mouseButtonEvent.m_unk_4 = EVENT_MOUSE_BUTTON;
            mouseButtonEvent.m_button = 2;
            mouseButtonEvent.m_isPressed = mouseEvent == 1;
            mouseButtonEvent.m_x = event.m_mouseX;
            mouseButtonEvent.m_y = event.m_mouseY;

            if (!GlobalEventManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                       "../../src/Gameplay/Core/EventsManager/EventManager.h");
            }
            GlobalEventManager::Singleton->raiseSync(mouseButtonEvent);
            break;
        }
        case 2:
        case 5: {
            EvMouseButton mouseButtonEvent;
            mouseButtonEvent.m_unk_4 = EVENT_MOUSE_BUTTON;
            mouseButtonEvent.m_button = 1;
            mouseButtonEvent.m_isPressed = mouseEvent == 2;
            mouseButtonEvent.m_x = event.m_mouseX;
            mouseButtonEvent.m_y = event.m_mouseY;

            if (!GlobalEventManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                       "../../src/Gameplay/Core/EventsManager/EventManager.h");
            }
            GlobalEventManager::Singleton->raiseSync(mouseButtonEvent);
            break;
        }
        case 6: {
            EvMouseMove mouseMoveEvent;
            mouseMoveEvent.m_unk_4 = EVENT_MOUSE_MOVE;
            mouseMoveEvent.m_x = event.m_mouseX;
            mouseMoveEvent.m_y = event.m_mouseY;

            if (!GlobalEventManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                       "../../src/Gameplay/Core/EventsManager/EventManager.h");
            }
            GlobalEventManager::Singleton->raiseSync(mouseMoveEvent);

            Application::GetInstance()->m_iguiElement = event.m_mouseX;
            Application::GetInstance()->m_cguiModalScreen = event.m_mouseY;
            break;
        }
        case 7: {
            EvMouseWheel mouseWheelEvent;
            mouseWheelEvent.m_unk_4 = EVENT_MOUSE_WHEEL;
            mouseWheelEvent.m_delta = static_cast<int>(event.m_wheel);

            if (!GlobalEventManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                       "../../src/Gameplay/Core/EventsManager/EventManager.h");
            }
            GlobalEventManager::Singleton->raiseSync(mouseWheelEvent);
            break;
        }
        }
        return true;
    }
    case 4: {
        int control = event.m_control;
        float value;
        if (static_cast<unsigned int>(control) <= 0xf) {
            value = static_cast<float>(event.m_controlValue);
        } else {
            if (!(control >= 0x14 && control <= 0x17) && control != 0x19)
                return true;

            int rawValue = event.m_controlValue;
            value = 0.0f;
            int magnitude = rawValue < 0
                ? static_cast<int>(0u - static_cast<unsigned int>(rawValue))
                : rawValue;
            if (magnitude > 0x102)
                value = static_cast<float>(rawValue) * (1.0f / 65536.0f);
        }

        EvJoystick joystickEvent;
        joystickEvent.m_unk_4 = EVENT_JOYSTICK;
        joystickEvent.m_control = control;
        joystickEvent.m_value = value;

        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->raiseSync(joystickEvent);
        return true;
    }
    default:
        return false;
    }
}
