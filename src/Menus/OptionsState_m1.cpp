#include "Menus/OptionsState.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern void fn_00443bc4(int level, const char *fmt, ...);
#define FLASH_DBG fn_00443bc4

extern FlashEventManager *fn_0004874f();
#define GetFlashEventManager fn_0004874f

namespace Menus {

void OptionsState::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }

    if (event.m_unk_8) {
        if (event.m_unk_20 == 0x114) {
            ProcessInputCheats(1);
            FLASH_DBG(8, "CHEAT_1");
        } else if (event.m_unk_20 == 0x115) {
            ProcessInputCheats(2);
            FLASH_DBG(8, "CHEAT_2");
        }
    }

    if (!AllButtonsReady() || m_unk_D0) {
        return;
    }

    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2) {
        return;
    }

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    switch (event.m_unk_20) {
    case 0x104:
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_back", soundPos, 0, false);
        FLASH_DBG(8, "BACK");
        ShowTexts(false);
        FlashManager::GetInstance()->GotoFrame("widgetOptions", "fade_out", true);
        m_unk_D0 = true;
        GetFlashEventManager()->RemoveAllObjects();
        break;
    case 0x119:
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        FlashManager::GetInstance()->PushMenu("LanguageSelectMenu", false);
        FLASH_DBG(8, "LANGUAGE");
        break;
    case 0x125:
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        FlashManager::GetInstance()->PushMenu("MainMenuControls", false);
        FLASH_DBG(8, "CONTROLS");
        break;
    case 0x126:
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        FlashManager::GetInstance()->PushMenu("MainMenuSounds", false);
        FLASH_DBG(8, "SOUNDS");
        break;
    case 0x127:
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        FlashManager::GetInstance()->PushMenu("MainMenuDisplay", false);
        FLASH_DBG(8, "DISPLAY");
        break;
    case 0x12f:
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        FLASH_DBG(8, "OPTIONS_HELP");
        FlashManager::GetInstance()->PushMenu("MainMenuHelpScrn", false);
        break;
    default:
        break;
    }
}

}
