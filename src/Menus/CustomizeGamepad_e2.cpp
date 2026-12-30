#include "Menus/CustomizeGamepad.h"
#include "game/CGameSettings.h"
#include "game/EvJoystick.h"
#include "game/EvKeyboard.h"
#include "game/IEvent.h"
#include <cstdio>

namespace Menus {

void CustomizeGamepad::Load()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }

    __builtin_memcpy(m_unk_F8, &CGameSettings::Singleton->m_unk_52C,
                     sizeof(m_unk_F8));
}

void CustomizeGamepad::SetDefaultControls()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }

    CGameSettings::Singleton->SetDefaultGamepadControls();
    Load();
    UpdateButtonsImages();
    m_unk_134 = false;
    m_unk_F4 = -1;
}

void CustomizeGamepad::onEvent(const IEvent *event, const EventManager *)
{
    if (static_cast<unsigned int>(m_unk_F4) > 9)
        return;

    if (event->m_unk_4 == EVENT_JOYSTICK) {
        const EvJoystick *joystick = static_cast<const EvJoystick *>(event);
        if (joystick->m_value != 1.0f)
            return;
        if (!IsValidButton(joystick->m_control))
            return;

        int selectedIndex = m_unk_F4;
        int control = joystick->m_control;
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
                   "../../src/GameSettings.h");
        }
        m_unk_F8[selectedIndex] =
            CGameSettings::Singleton->GetBtnIDfromCurrentGamepad(control);

        UpdateButtonImage(m_unk_F4);
        selectedIndex = m_unk_F4;
        int buttonId = m_unk_F8[selectedIndex];
        for (int index = 0; index < 10; ++index) {
            if (index != selectedIndex && m_unk_F8[index] == buttonId) {
                m_unk_F8[index] = -1;
                break;
            }
        }

        ExitListenerMode();
    } else if (event->m_unk_4 == EVENT_KEYBOARD) {
        const EvKeyboard *keyboard = static_cast<const EvKeyboard *>(event);
        if (keyboard->m_keycode != 0x1b || keyboard->m_pressed)
            return;

        UpdateButtonImage(m_unk_F4);
        ExitListenerMode();
    }
}

CustomizeGamepad::CustomizeGamepad(int stateId)
    : MenuState(0)
    , m_unk_F0(stateId)
{
}

}
