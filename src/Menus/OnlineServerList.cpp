#include "glitch/ps/PSConstants.h"
#include "Menus/OnlineServerList.h"
#include "functions.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashJoinGameTable.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/SEventInfo.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "game/_ROOM_INFO.h"
#include "glitch/core/vector3d.h"
#include <stdio.h>

extern "C" void XP_API_MEMSET(void *, int, unsigned int);

struct SLevelInfoMP
{
    const char *m_mapPath;
    const char *m_name;
    int m_nameId;
};

enum
{
    GAMES_PER_PAGE = 6,
    DEBUG_ONLINE = 8,

    EVENT_CLICK = 2,
    EVENT_BUTTON_HOVER = 14,

    BUTTON_BACK = 0x104,
    TABLE_GAMES = 0x1dd,
    BUTTON_JOIN = 0x1fc,
    BUTTON_REFRESH = 0x1fd,
    BUTTON_PAGE_LEFT = 0x1fe,
    BUTTON_PAGE_RIGHT = 0x1ff,

    STR_DEATHMATCH = 605,
    STR_TEAM_DEATHMATCH = 606
};

static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {

void OnlineServerList::GotFocus()
{
    MenuState::GotFocus();
    LocalizePage();
    m_unk_DC = 1;

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        if (m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_LEFT || m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_RIGHT)
            m_unk_5C[i]->SetState(4);
    }

    m_unk_5C[m_unk_D4]->SetState(1);
    FlashManager::GetInstance()->SetVisible("txt_pages_online", false, false);
    GetFlashEventManager()->SetHandler(this);

    if (MpManager::GetInstance()->m_unk_28 > 0) {
        XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_7, LOBBY_STATE_3);
        XPlayerManager::GetInstance()->m_unk_4->IsHandleEventFilterRoom_Friend(1);
    } else {
        XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_6, LOBBY_STATE_3);
        XPlayerManager::GetInstance()->m_unk_4->IsHandleEventFilterRoom_Condition();
    }

    m_unk_D8 = false;
    m_unk_CC = 0;
    ShowTablePage();

    if (m_flashJoinGameTable) {
        DeterminePageCount();
        m_flashJoinGameTable->SetVisible(false);
        ShowTablePage();
    }
}

void OnlineServerList::Update()
{
    if (m_unk_D0 == -1)
        m_unk_5C[m_unk_D4]->SetState(1);

    if (UpdateLobbyConnectionStatus())
        return;

    if (m_flashJoinGameTable && !m_unk_D8 && XPlayerManager::GetInstance()->m_unk_4->m_unk_158 > 0) {
        DeterminePageCount();
        m_flashJoinGameTable->SetVisible(false);
        ShowTablePage();
        m_unk_D8 = true;
    }

    if (m_unk_DC == 1)
        ShowTexts();

    if (m_unk_A4 > -1 && m_unk_A4 < static_cast<int>(m_unk_5C.size())) {
        FlashEventableObject *object = m_unk_5C[m_unk_A4];
        if (object->m_unk_4 != 1 && object->m_unk_4 != 4 && object->m_unk_4 != 8)
            object->SetState(8);
    }
}

void OnlineServerList::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;

    if (event.m_unk_C == EVENT_CLICK) {
        switch (event.m_unk_20) {
        case BUTTON_PAGE_LEFT:
            --m_unk_C8;
            ShowTablePage();
            FLASH_DBG(DEBUG_ONLINE, "MP_ONLINE_ARROW_LEFT SHOW PAGE %d", m_unk_C8);
            GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
            break;
        case BUTTON_PAGE_RIGHT:
            ++m_unk_C8;
            ShowTablePage();
            FLASH_DBG(DEBUG_ONLINE, "MP_ONLINE_ARROW_RIGHT SHOW PAGE %d", m_unk_C8);
            GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
            break;
        case TABLE_GAMES:
            m_flashJoinGameTable->SetTableTouched(event.m_unk_18, event.m_unk_1C);
            m_unk_D0 = GetSelectedGame();
            if (m_unk_D0 > -1)
                m_unk_5C[m_unk_D4]->SetState(0);
            FLASH_DBG(DEBUG_ONLINE, "MP_TABLE_ONLINE_JOIN CHOSEN GAME INDEX IS %d", m_unk_D0);
            break;
        case BUTTON_JOIN:
            if (m_unk_D0 != -1) {
                VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
                FLASH_DBG(DEBUG_ONLINE, "MP_ONLINE_JOIN SHOW %d", m_unk_C8);
                m_unk_D0 = GetSelectedGame();
                FLASH_DBG(DEBUG_ONLINE, "MP_ONLINE_JOIN  GAME INDEX %d", m_unk_D0);

                int xp = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
                char playerInfo[20] = {0};
                XP_API_MEMSET(playerInfo, 0, sizeof(playerInfo));
                sprintf(playerInfo, "%d|%d|%d", 0, 0, xp);

                XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_12, LOBBY_STATE_3);
                XPlayerManager::GetInstance()->m_unk_4->IsHandleEventJoinRoom(m_unk_D0, 3, playerInfo);
                MpManager::GetInstance()->m_unk_4DA = false;
                FlashManager::GetInstance()->PushMenu("OnlineConnectToServer", false);
            }
            break;
        case BUTTON_REFRESH:
            if (MpManager::GetInstance()->m_unk_28 > 0) {
                XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_7, LOBBY_STATE_3);
                XPlayerManager::GetInstance()->m_unk_4->IsHandleEventFilterRoom_Friend(1);
            } else {
                XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_6, LOBBY_STATE_3);
                XPlayerManager::GetInstance()->m_unk_4->IsHandleEventFilterRoom_Condition();
            }
            m_unk_D0 = -1;
            m_unk_D8 = false;
            m_unk_CC = 0;
            ShowTablePage();
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FLASH_DBG(DEBUG_ONLINE, "FlashButton::MP_ONLINE_REFRESH");
            break;
        case BUTTON_BACK:
            VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashManager::GetInstance()->PopMenu(false);
            FLASH_DBG(DEBUG_ONLINE, "FlashButton::BACK");
            break;
        }
    }
}

void OnlineServerList::ShowTablePage()
{
    if (m_unk_CC <= 0) {
        m_flashJoinGameTable->ResetTable();
    } else {
        if (m_unk_C8 >= m_unk_CC)
            m_unk_C8 = 0;
        else if (m_unk_C8 < 0)
            m_unk_C8 = m_unk_CC - 1;

        m_flashJoinGameTable->ResetTable();
        int first = m_unk_C8 * GAMES_PER_PAGE;
        if (first < XPlayerManager::GetInstance()->m_unk_4->m_unk_158) {
            for (int i = first; i < first + GAMES_PER_PAGE; ++i) {
                if (i >= XPlayerManager::GetInstance()->m_unk_4->m_unk_158)
                    break;
                _ROOM_INFO *room = XPlayerManager::GetInstance()->m_unk_4->m_unk_150[i];

                int gameType;
                int map;
                int timeLimit;
                int killLimit;
                int mode;
                int maxPlayers;
                int isRanked;
                int isFriendsOnly;
                sscanf(room->m_unk_20, "%d|%d|%d|%d|%d|%d", &gameType, &map, &timeLimit, &killLimit, &mode, &maxPlayers,
                    &isRanked, &isFriendsOnly);
                m_flashJoinGameTable->AddTableVisibleRow(room->m_unk_4, GetString(GetLevelInfoMP(map)->m_nameId),
                    room->m_unk_14, maxPlayers, GetString(gameType == 1 ? STR_TEAM_DEATHMATCH : STR_DEATHMATCH));
            }
        }
    }

    char pageText[128];
    GXCharToChar(pageText, GetString(1039), false);
    char ofText[128];
    GXCharToChar(ofText, GetString(1038), false);
    int page = m_unk_C8 + 1;
    int pageCount = m_unk_CC;
    if (pageCount > 0) {
        std::string text(pageText);
        text += " ";
        text += m_flashJoinGameTable->IntToString(page);
        text += " ";
        text += ofText;
        text += " ";
        text += m_flashJoinGameTable->IntToString(pageCount);
        FlashManager::GetInstance()->SetText("txt_pages_online", text.c_str(), false);
        FlashManager::GetInstance()->SetVisible("txt_pages_online", true, false);
    } else {
        FlashManager::GetInstance()->SetVisible("txt_pages_online", false, false);
    }

    m_unk_D0 = GetSelectedGame();
}

void OnlineServerList::DeterminePageCount()
{
    m_unk_CC = 0;
    int gameCount = XPlayerManager::GetInstance()->m_unk_4->m_unk_158;
    if (gameCount > 0) {
        int pages = gameCount / GAMES_PER_PAGE;
        if (gameCount % GAMES_PER_PAGE != 0)
            ++pages;
        m_unk_CC = pages;
    }

    if (m_unk_CC > 1) {
        for (int i = 0; i < m_unk_5C.size(); ++i) {
            if (m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_LEFT || m_unk_5C[i]->m_unk_8 == BUTTON_PAGE_RIGHT)
                m_unk_5C[i]->SetState(0);
        }
    }
}

int OnlineServerList::GetSelectedGame()
{
    int selected = m_flashJoinGameTable->GetActiveRow();
    if (selected > -1) {
        selected += m_unk_C8 * GAMES_PER_PAGE;
        if (selected > -1 && selected < XPlayerManager::GetInstance()->m_unk_4->m_unk_158)
            return selected;
    }
    return -1;
}

void OnlineServerList::FocusRightControl()
{
    int index = m_unk_A4;
    do {
        ++index;
        if (index >= 3)
            index = 0;
        if (index == m_unk_A4)
            return;
    } while (m_unk_5C[index]->m_unk_4 == 1);
    FocusButton(index);
}

void OnlineServerList::FocusLeftControl()
{
    int index = m_unk_A4;
    do {
        --index;
        if (index <= -1)
            index = 2;
        if (index == m_unk_A4)
            return;
    } while (m_unk_5C[index]->m_unk_4 == 1);
    FocusButton(index);
}

OnlineServerList::OnlineServerList()
    : MenuState("OnlineServerList"),
      m_unk_C8(0),
      m_unk_CC(0),
      m_unk_D0(-1),
      m_unk_D8(false),
      m_unk_DC(0)
{
    m_unk_90.push_back(24);

    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false));
    m_unk_5C.push_back(new FlashButton("btn_online_refresh", BUTTON_REFRESH, "txt_refresh2", 268, false, false));
    m_unk_5C.push_back(new FlashButton("btn_online_join1", BUTTON_JOIN, "txt_join2", 270, false, false));
    m_unk_D4 = static_cast<int>(m_unk_5C.size()) - 1;

    m_unk_5C.push_back(new FlashButton("btn_arrow_online_left", BUTTON_PAGE_LEFT, NULL, -1, false, false));
    m_unk_5C.push_back(new FlashButton("btn_arrow_online_right", BUTTON_PAGE_RIGHT, NULL, -1, false, false));

    m_flashJoinGameTable = new FlashJoinGameTable("tonline", "mc_tonline", TABLE_GAMES, GAMES_PER_PAGE);
    m_unk_5C.push_back(m_flashJoinGameTable);
}

OnlineServerList::~OnlineServerList()
{
}

void OnlineServerList::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
    CGameSettings::GetInstance()->m_unk_68 = 0;
}

void OnlineServerList::LocalizePage()
{
    char text[1024];
    GXCharToChar(text, GetString(735), false);
    FlashManager::GetInstance()->SetText("txt_title_host_online", text, false);
    FlashManager::GetInstance()->SetVisible("txt_title_host_online", true, false);

    GXCharToChar(text, GetString(815), false);
    FlashManager::GetInstance()->SetText("txt_title_map_online", text, false);
    FlashManager::GetInstance()->SetVisible("txt_title_map_online", true, false);

    GXCharToChar(text, GetString(740), false);
    FlashManager::GetInstance()->SetText("txt_title_players_online", text, false);
    FlashManager::GetInstance()->SetVisible("txt_title_players_online", true, false);

    GXCharToChar(text, GetString(816), false);
    FlashManager::GetInstance()->SetText("txt_title_type_online", text, false);
    FlashManager::GetInstance()->SetVisible("txt_title_type_online", true, false);

    GXCharToChar(text, GetString(160), false);
    FlashManager::GetInstance()->SetText("txt_jointitle", text, false);
    FlashManager::GetInstance()->SetVisible("title_localjoin", true, false);
}

void OnlineServerList::ShowTexts()
{
    FlashManager *flashManager = FlashManager::GetInstance();
    char text[1024];
    GXCharToChar(text, GetString(268), false);
    flashManager->SetText("txt_refresh2", text, false);
    flashManager->SetVisible("btn_online_refresh", true, false);

    GXCharToChar(text, GetString(270), false);
    flashManager->SetText("txt_join2", text, false);
    flashManager->SetVisible("btn_online_join1", true, false);
}

void OnlineServerList::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_weaponSwitcher->m_unk_C != EVENT_BUTTON_HOVER && event.m_unk_20 != BUTTON_PAGE_LEFT
        && event.m_unk_20 != BUTTON_PAGE_RIGHT)
        MenuState::HandleMouseMoveEvent(event);
}

void OnlineServerList::FocusLowerControl()
{
}

void OnlineServerList::FocusUpperControl()
{
}

bool OnlineServerList::Notify(const MenuWidget *, int)
{
    return true;
}

}
