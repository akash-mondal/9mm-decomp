#include "Menus/MainMenuConfirm.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/EvKeyboard.h"
#include "game/FlashButton.h"
#include "game/FlashManager.h"
#include "game/GS_MainMenuLoading.h"
#include "game/VoxSoundManager.h"
#include "game/gxStateStack.h"
#include "glitch/core/vector3d.h"

extern void fn_00443bc4(int level, const char *fmt, ...);
#define FLASH_DBG fn_00443bc4

extern int S_GetTime();
extern void SetBlackScreen(bool);
extern int GetResolutionIndex();
extern void ChangeGameResolution(int);
extern unsigned int GetCurrentGameResolution();
extern void CloseApp();

extern bool g_0051461c;
extern bool g_00514620;

namespace Menus {

extern int resChangetimer;

void MainMenuConfirm::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!event->m_pressed) {
        return;
    }

    switch (event->m_keycode) {
    case 13:
    case 32: {
        int focused = m_unk_A4;
        if (focused >= 0) {
            int count = static_cast<int>(m_unk_5C.size());
            if (focused <= count - 1 && count != 0) {
                DoClickOnButton(m_unk_5C[focused]);
            }
        }
        break;
    }
    case 27:
        if (m_unk_D4) {
            DoClickOnButton(m_unk_D4);
        }
        break;
    case 37: {
        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
        FocusLeftControl();
        break;
    }
    case 38: {
        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
        FocusUpperControl();
        break;
    }
    case 39: {
        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
        FocusRightControl();
        break;
    }
    case 40: {
        glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_tap_continue", soundPos, 0, false);
        FocusLowerControl();
        break;
    }
    default:
        break;
    }
}

void MainMenuConfirm::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2) {
        return;
    }

    const char *soundName = "sfx_menu_confirm";
    switch (event.m_unk_20) {
    case 0x166:
        FLASH_DBG(8, "MM_CFA_BTN_YES");
        DetermineAndDoPropperAction(0);
        if (S_GetTime() <= m_unk_E0 + 1000) {
            return;
        }
        m_unk_E0 = S_GetTime();
        break;
    case 0x167:
        FLASH_DBG(8, "MM_CFA_BTN_NO");
        DetermineAndDoPropperAction(1);
        soundName = "sfx_menu_back";
        break;
    case 0x168:
        FLASH_DBG(8, "MM_CFA_BTN_OK");
        DetermineAndDoPropperAction(2);
        break;
    case 0x169:
        FLASH_DBG(8, "MM_CFA_BTN_LATER");
        DetermineAndDoPropperAction(3);
        break;
    default:
        return;
    }

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(soundName, soundPos, 0, false);
}

}
