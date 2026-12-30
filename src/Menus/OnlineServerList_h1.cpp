// Menus/OnlineServerList_h1.cpp
#include "Menus/OnlineServerList.h"
#include "game/Application.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/FlashEventableObject.h"
#include "game/FlashEventManager.h"
#include "game/FlashJoinGameTable.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "game/_ROOM_INFO.h"
#include "glitch/core/vector3d.h"

void GXCharToChar(char *, const char *, bool);
void FLASH_DBG(int, char *, ...);
extern "C" void XP_API_MEMSET(void *, int, unsigned int);
extern FlashEventManager *fn_001a4dcd();

struct SLevelInfoMP {
    int m_unk_0;
    int m_unk_4;
    int m_name;
    int m_unk_C;
    int m_unk_10;
};

const SLevelInfoMP *GetLevelInfoMP(int);

const int kGamesPerPage = 6;


namespace Menus {

void OnlineServerList::ShowTablePage()
{
    if (m_unk_CC >= 1) {
        if (m_unk_CC <= m_unk_C8)
            m_unk_C8 = 0;
        else if (m_unk_C8 < 0)
            m_unk_C8 = m_unk_CC - 1;
    }
    m_flashJoinGameTable->ResetTable();

    if (m_unk_CC >= 1) {
        int firstRow = m_unk_C8 * kGamesPerPage;
        if (!XPlayerManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                   "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
        CLobbySkin *lobbySkin = XPlayerManager::Singleton->m_unk_4;
        if (firstRow < lobbySkin->m_unk_158) {
            for (int row = firstRow; row != firstRow + kGamesPerPage; ++row) {
                if (!XPlayerManager::Singleton)
                    printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xc9,
                           "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
                if (row >= XPlayerManager::Singleton->m_unk_4->m_unk_158)
                    break;
                _ROOM_INFO *room = lobbySkin->m_unk_150[row];
                int values[6];
                sscanf(room->m_unk_20, "%d|%d|%d|%d|%d|%d", &values[0], &values[1], &values[2], &values[3],
                       &values[4], &values[5]);

                CStrings *strings = Application::GetInstance()->m_unk_44;
                std::string type(strings->m_unk_0 + strings->m_unk_4[0x25d + (values[0] == 1)]);
                int levelNameIndex = GetLevelInfoMP(values[1])->m_name;
                strings = Application::GetInstance()->m_unk_44;
                std::string level(strings->m_unk_0 + strings->m_unk_4[levelNameIndex]);
                std::string name(room->m_unk_4);
                m_flashJoinGameTable->AddTableVisibleRow(type, level, room->m_unk_14, values[5], name);
            }
        }
    }

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char pageText[128];
    GXCharToChar(pageText, strings->m_unk_0 + strings->m_unk_4[0x103c / 4], false);
    strings = Application::GetInstance()->m_unk_44;
    char ofText[128];
    GXCharToChar(ofText, strings->m_unk_0 + strings->m_unk_4[0x1038 / 4], false);

    if (m_unk_CC >= 1) {
        std::string text(pageText);
        text.append(" ");
        text.append(m_flashJoinGameTable->IntToString(m_unk_C8 + 1));
        text.append(" ");
        text.append(ofText);
        text.append(" ");
        text.append(m_flashJoinGameTable->IntToString(m_unk_CC));
        FlashManager::GetInstance()->SetText("txt_pages_online", text.c_str(), false);
        FlashManager::GetInstance()->SetVisible("txt_pages_online", true, false);
    } else {
        FlashManager::GetInstance()->SetVisible("txt_pages_online", false, false);
    }

    m_unk_D0 = GetSelectedGame();
}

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
