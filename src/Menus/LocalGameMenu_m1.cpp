#include "Menus/LocalGameMenu.h"
#include "game/FlashButton.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/SEventInfo.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <cstdio>

extern void fn_00443bc4(int level, char *fmt, ...); // FLASH_DBG thunk
#define FLASH_DBG fn_00443bc4

namespace Menus {

static void PushInt(std::vector<int> &values, const int &value)
{
    values.push_back(value);
}

LocalGameMenu::LocalGameMenu()
    : MenuState("LocalGameMenu")
    , m_unk_C1(true)
    , m_unk_C2(false)
{
    PushInt(m_unk_90, 8);
    m_unk_5C.push_back(new FlashButton("btn_lok_creategame", 0x1c3, "txt_creategame", 0x10d, false, false));
    m_unk_5C.push_back(new FlashButton("btn_lok_joingame", 0x1c4, "txt_joingame", 0x10e, false, false));
    m_unk_5C.push_back(new FlashButton("btn_lok_changename", 0x1c5, "txt_changename", 0x2f5, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", 0x104, "txt_back", 0x54, false, false));
}

void LocalGameMenu::HandleEvent(const SEventInfo &ev)
{
    if (!m_eventInfo.m_unk_4 && ev.m_unk_C == 2) {
        m_eventInfo = ev;
    }

    if (!AllButtonsReady()) {
        return;
    }
    m_eventInfo.m_unk_4 = 0;

    if (ev.m_unk_C != 2) {
        return;
    }


    switch (ev.m_unk_20) {
    case 0x1c2:
        FLASH_DBG(8, "QUICKMATCH");
        break;
    case 0x1c3: {
        if (!MpManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        }
        MpManager::Singleton->MP_ResetGameDetails();
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(), 0, false);
        FlashManager::GetInstance()->PushMenu("CreateGameMenu", false);
        break;
    }
    case 0x1c4: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(), 0, false);
        MpManager *mpManager = MpManager::Singleton;
        if (!mpManager) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        }
        if (MpManager::Singleton->IsBluetooth()) {
            FlashManager::GetInstance()->PushMenu("JoinGameMenuBT", false);
        } else {
            if (!MpManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                       "../../src/MultiplayerManager/MpManager.h");
            }
            if (MpManager::Singleton->IsWiFi()) {
                FlashManager::GetInstance()->PushMenu("JoinGameMenu", false);
            }
        }
        break;
    }
    case 0x1c5: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(), 0, false);
        FLASH_DBG(8, "MP_NICK");
        FlashManager::GetInstance()->PushMenu("MpChangeNick", false);
        break;
    }
    case 0x104: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(), 0, false);
        FLASH_DBG(8, "BACK");
        ShowTexts(false);
        m_unk_C2 = true;
        break;
    }
    default:
        break;
    }
}

}
