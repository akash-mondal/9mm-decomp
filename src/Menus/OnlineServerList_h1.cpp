// Menus/OnlineServerList_h1.cpp
#include "Menus/OnlineServerList.h"
#include "game/Application.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashJoinGameTable.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "glitch/core/vector3d.h"

void FLASH_DBG(int, char *, ...);
extern "C" void XP_API_MEMSET(void *, int, unsigned int);
extern FlashEventManager *fn_001a4dcd();

namespace Menus {

void OnlineServerList::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4) {
        if (event.m_unk_C != 2)
            return;
        m_eventInfo = event;
    }
    if (event.m_unk_C != 2)
        return;


    switch (event.m_unk_20) {
    case 0x1fc: { // join game
        if (m_unk_D0 == -1)
            break;
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        VoxSoundManager::Singleton->Play("sfx_menu_confirm_level", position, 0, false);
        FLASH_DBG(8, "MP_ONLINE_JOIN SHOW %d", m_unk_C8);
        int gameIndex = GetSelectedGame();
        m_unk_D0 = gameIndex;
        FLASH_DBG(8, "MP_ONLINE_JOIN  GAME INDEX %d", gameIndex);
        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        int xp = static_cast<XPlayerLeaderBoard *>(XPlayerManager::Singleton->m_online->m_unk_4)
                     ->getCurrentPlayerLeaderboardXP();
        char playerInfo[20];
        XP_API_MEMSET(playerInfo, 0, sizeof(playerInfo));
        sprintf(playerInfo, "%d|%d|%d", 0, 0, xp);
        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        CLobbySkin *lobbySkin = XPlayerManager::Singleton->m_unk_4;
        lobbySkin->SetOnlineState(LOBBY_STATE_12, LOBBY_STATE_3);
        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        lobbySkin->IsHandleEventJoinRoom(m_unk_D0, 3, playerInfo);
        if (!MpManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        MpManager::Singleton->m_unk_4DA = false;
        FlashManager::GetInstance()->PushMenu("OnlineConnectToServer", false);
        break;
    }

    case 0x1dd: { // table touched
        m_flashJoinGameTable->SetTableTouched(event.m_unk_18, event.m_unk_1C);
        m_unk_D0 = GetSelectedGame();
        if (m_unk_D0 >= 0)
            m_unk_5C[m_unk_D4]->SetState(0);
        FLASH_DBG(8, "MP_TABLE_ONLINE_JOIN CHOSEN GAME INDEX IS %d", m_unk_D0);
        break;
    }

    case 0x104: { // back
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        VoxSoundManager::Singleton->Play("sfx_menu_back", position, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        FLASH_DBG(8, "FlashButton::BACK");
        break;
    }

    case 0x1fe: // previous page
    case 0x1ff: { // next page
        const bool next = event.m_unk_20 == 0x1ff;
        m_unk_C8 += next ? 1 : -1;
        ShowTablePage();
        if (next)
            FLASH_DBG(8, "MP_ONLINE_ARROW_RIGHT SHOW PAGE %d", m_unk_C8);
        else
            FLASH_DBG(8, "MP_ONLINE_ARROW_LEFT SHOW PAGE %d", m_unk_C8);
        fn_001a4dcd()->GetObject(event.m_unk_20)->SetState(0);
        break;
    }

    case 0x1fd: { // refresh
        if (!MpManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        int friendCount = MpManager::Singleton->m_unk_28;
        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        CLobbySkin *lobbySkin = XPlayerManager::Singleton->m_unk_4;
        if (friendCount >= 1) {
            lobbySkin->SetOnlineState(LOBBY_STATE_7, LOBBY_STATE_3);
            if (!XPlayerManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                       "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            lobbySkin->IsHandleEventFilterRoom_Friend(1);
        } else {
            lobbySkin->SetOnlineState(LOBBY_STATE_6, LOBBY_STATE_3);
            if (!XPlayerManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                       "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
            lobbySkin->IsHandleEventFilterRoom_Condition();
        }
        m_unk_D0 = -1;
        m_unk_D8 = false;
        m_unk_CC = 0;
        ShowTablePage();
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                   "../../src/IO/Audio/VoxSoundManager.h");
        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", position, 0, false);
        FLASH_DBG(8, "FlashButton::MP_ONLINE_REFRESH");
        break;
    }

    default:
        break;
    }
}

}
