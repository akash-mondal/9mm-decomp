#include "Menus/DetectGamepad.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/EvJoystick.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <cmath>

void GXCharToChar(char *, const char *, bool);
extern "C" FlashEventManager *fn_000a5d43();

extern int g_BtnsSequence[16];
extern const char *g_buttonsNames[12];
extern unsigned char *g_005149ec;
extern int *g_005149f0;

namespace Menus {

extern int g_axisDetected;
extern int g_axisMove;

void DetectGamepad::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
        m_eventInfo = event;

    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 0)
        return;

    const char *sound;
    if (event.m_unk_20 == 0x14) {
        sound = "sfx_dealer_int_wrong_answer";
    } else if (event.m_unk_20 == 0x104) {
        sound = "sfx_menu_back";
    } else {
        return;
    }

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, soundPos, 0, false);
    FlashManager::GetInstance()->PopMenu(false);
}

void DetectGamepad::onEvent(const IEvent *event, const EventManager *)
{
    if (event->m_unk_4 != EVENT_JOYSTICK)
        return;

    const EvJoystick *joystick = static_cast<const EvJoystick *>(event);
    char text[1024];

    if (m_unk_D4 == 12 || m_unk_D4 == 13) {
        if (joystick->m_control != 0x19 || std::fabs(joystick->m_value) != 1.0f)
            return;

        if (g_axisDetected == -1) {
            g_axisDetected = *g_005149f0;
            g_axisMove = static_cast<int>(joystick->m_value);
        } else if (g_axisDetected != *g_005149f0) {
            g_axisDetected = -1;
            g_axisMove = 0;
        } else if (joystick->m_value != static_cast<float>(g_axisMove)) {
            if (m_unk_D4 == 12) {
                FlashManager::GetInstance()->SetVisible("Stick_anim_left", false, false);
                FlashManager::GetInstance()->SetVisible("Stick_anim_right", true, false);
                CStrings *strings = Application::GetInstance()->m_unk_44;
                GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x15ec / 4], false);
                FlashManager::GetInstance()->SetText("Gamepad_text", text, false);
                FlashManager::GetInstance()->SetVisible("Gamepad_text", true, false);
            }

            int detectedAxis = g_axisDetected;
            int mappingSlot = m_unk_D0;
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                       "../../src/GameSettings.h");
            }
            CGameSettings::Singleton->m_unk_7C[mappingSlot * 2 + m_unk_D4 + 3] = detectedAxis;

            g_axisDetected = -1;
            g_axisMove = 0;
            ++m_unk_D4;

            glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
            if (!VoxSoundManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                       "../../src/IO/Audio/VoxSoundManager.h");
            }
            VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
        }
        return;
    }

    if (m_unk_D4 > 11)
        return;
    if (joystick->m_value != 1.0f)
        return;

    int control = joystick->m_control;
    int buttonIndex = g_BtnsSequence[m_unk_D4];
    int mappingSlot = m_unk_D0;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_7C[mappingSlot * 16 + buttonIndex + 0x2d] = control;

    FlashManager::GetInstance()->SetVisible(
        g_buttonsNames[g_BtnsSequence[m_unk_D4]], false, false);

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);

    int nextIndex = ++m_unk_D4;
    if (nextIndex <= 11) {
        FlashManager::GetInstance()->SetVisible(
            g_buttonsNames[g_BtnsSequence[nextIndex]], true, false);
    } else {
        FlashManager::GetInstance()->SetVisible("Stick_anim_left", true, false);
        CStrings *strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x15f0 / 4], false);
        FlashManager::GetInstance()->SetText("Gamepad_text", text, false);
        FlashManager::GetInstance()->SetVisible("Gamepad_text", true, false);
        *g_005149ec = 1;
    }
}

void DetectGamepad::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->m_unk_284 = true;

    if (m_unk_C8 == 0x21) {
        FlashManager::GetInstance()->SetVisible("widgetIGM", true, false);
        FlashManager::GetInstance()->SetVisible("Gamepad_menu_BG", true, false);
    }

    char text[1024];
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x153c / 4], false);
    FlashManager::GetInstance()->SetText("txt_title_detect", text, false, true);
    FlashManager::GetInstance()->SetVisible("txt_title_detect", true, false);

    strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x15e8 / 4], false);
    FlashManager::GetInstance()->SetText("Gamepad_text", text, false);
    FlashManager::GetInstance()->SetVisible("Gamepad_text", true, false);

    long gamepadId = Application::GetInstance()->m_unk_B0;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    int slot = CGameSettings::Singleton->FindGamepadMapSlot(gamepadId);
    m_unk_D0 = slot;
    if (slot == -1) {
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                   "../../src/GameSettings.h");
        }
        slot = CGameSettings::Singleton->FindGamepadMapFreeSlot();
        m_unk_D0 = slot;
        if (slot == -1) {
            m_unk_D0 = 0;
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                       "../../src/GameSettings.h");
            }
            CGameSettings::Singleton->EraseGamepadMappingSlot(0);
        }
    }

    FlashManager::GetInstance()->SetVisible(g_buttonsNames[0], false, false);
    for (int i = 1; i < 12; ++i)
        FlashManager::GetInstance()->SetVisible(g_buttonsNames[i], false, false);
    FlashManager::GetInstance()->SetVisible("Stick_anim_right", false, false);
    FlashManager::GetInstance()->SetVisible("Stick_anim_left", false, false);
    m_unk_D4 = 0;
    FlashManager::GetInstance()->SetVisible(g_buttonsNames[g_BtnsSequence[0]], true, false);

    fn_000a5d43()->SetHandler(this);
    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 107,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(EVENT_JOYSTICK, this);
}

void DetectGamepad::Update()
{
    MenuState::Update();
    if (m_unk_D4 != 0xe)
        return;

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_7C[m_unk_D0 * 16 + 0x39] = 0xc;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_7C[m_unk_D0 * 16 + 0x3a] = 0xd;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_7C[m_unk_D0 * 16 + 0x3c] = 0xf;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_7C[m_unk_D0 * 16 + 0x3b] = 0xe;

    for (int i = 0; i < 16; ++i) {
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                   "../../src/GameSettings.h");
        }
        if (CGameSettings::Singleton->m_unk_7C[m_unk_D0 * 16 + i + 0x2d] == -1)
            return;
    }

    long gamepadId = Application::GetInstance()->m_unk_B0;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_7C[m_unk_D0] = gamepadId;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_78 = m_unk_D0;
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->Save();

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_menu_back", soundPos, 0, false);
    FlashManager::GetInstance()->PopMenu(false);
    *g_005149ec = 0;
}

}
