#include "glitch/ps/PSConstants.h"
// Menus/OnlineAdvancedMenu.cpp
// The page on which an online game is configured, created or searched for.
#include "Menus/OnlineAdvancedMenu.h"
#include "Menus/MainMenuConfirm.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/EvKeyboard.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashMultiTextButton.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "game/_ROOM_INFO.h"
#include "glitch/core/vector3d.h"
#include <cstdio>

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
void GLLSendInviteMessage();
int random(int);
extern "C" void XP_API_MEMSET(void *, int, unsigned int);

struct SLevelInfoMP
{
    const char *m_mapPath;
    int m_unk_4;
    int m_nameId;
};
const SLevelInfoMP *GetIGMLevelInfoMP(int);

enum
{
    ANY = -1,

    EVENT_SLIDE = 0,
    EVENT_CLICK = 2,

    BUTTON_BACK = 260,
    SLIDER_LEVEL = 495,
    BUTTON_LEVEL_FORWARD = 496,
    BUTTON_LEVEL_BACKWARD = 497,
    BUTTON_GAME_TYPE = 498,
    BUTTON_TIME_LIMIT = 499,
    BUTTON_SCORE_LIMIT = 500,
    BUTTON_PLAYER_LIMIT = 501,
    BUTTON_AIM_ASSIST = 502,
    BUTTON_FRIENDS_ONLY = 503,
    BUTTON_UNUSED = 504,
    BUTTON_CREATE = 505,
    BUTTON_JOIN = 506,
    BUTTON_RESET = 507,

    OBJECT_ARROW_MENU = 12,
    OBJECT_MULTI_TEXT_BUTTON = 16,

    KEY_RETURN = 13,
    KEY_ESCAPE = 27,
    KEY_SPACE = 32,
    KEY_LEFT = 37,
    KEY_UP = 38,
    KEY_RIGHT = 39,
    KEY_DOWN = 40,

    GAME_TYPE_DEATHMATCH = 1,
    GAME_TYPE_TEAM = 2,

    PARAMETER_GAME_TYPE = 0,
    PARAMETER_LEVEL = 1,
    PARAMETER_TIME_LIMIT = 2,
    PARAMETER_SCORE_LIMIT = 3,
    PARAMETER_AIM_ASSIST = 4,
    PARAMETER_PLAYER_LIMIT = 5,

    COLUMN_BACK = 2,
    COLUMN_OPTIONS = 1,
    COLUMN_LEVEL = 0,

    INVITE_PENDING = 2
};

const compareOptT COMPARE_EQUAL = static_cast<compareOptT>(2);
const compareOptT COMPARE_AT_MOST = static_cast<compareOptT>(5);

namespace
{
const int BTN_GAMET_VAL[] = { ANY, GAME_TYPE_DEATHMATCH, GAME_TYPE_TEAM };
const int BTN_LVL_VAL[] = { ANY, 1, 3, 2, 0 };
const int BTN_TIME_LIMIT_VAL[] = { ANY, 5, 10, 15, 20 };
const int BTN_SCORE_LIMIT_VAL[] = { ANY, 10, 15, 30, 50, 0 };
const int BTN_PLAYERL_VAL[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
const int BTN_AIM_ASSIST_VAL[] = { ANY, 0, 1 };
const int BTN_FRIENDS_ONLY_VAL[] = { 1, 0 };
}

#define COUNT_OF(table) (sizeof(table) / sizeof((table)[0]))

static const char *GetString(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static inline bool IsArrowMenu(const FlashEventableObject *object)
{
    return object->m_unk_C == OBJECT_ARROW_MENU;
}

static FlashEventManager *GetFlashEventManager()
{
    return FlashManager::GetInstance()->GetEvManager();
}

namespace Menus {

void OnlineAdvancedMenu::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == EVENT_SLIDE) {
        if (event.m_unk_20 == SLIDER_LEVEL) {
            FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(SLIDER_LEVEL));
            if (!event.m_unk_24)
                menu->Slide(event.m_unk_18, event.m_unk_1C);
        }
        return;
    }
    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20) {
    case BUTTON_GAME_TYPE: {
        FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_GAME_TYPE));
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->IsSlideingNow()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            button->GoForward();
            int index = button->GetContentIndex();
            ShowGameTypeIcons(index);
            MpManager::GetInstance()->m_unk_C = BTN_GAMET_VAL[index];
            CGameSettings::GetInstance()->m_unk_56C = BTN_GAMET_VAL[index];
            FLASH_DBG(8, "MP_GAMETYPE index %d", index);
        }
        break;
    }
    case SLIDER_LEVEL: {
        if (!m_unk_10C) {
            m_unk_FC = false;
            SetEnabledOtherObjects(m_unk_A4, true);
        }
        m_unk_10C = 0;
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(event.m_unk_20));
        menu->EndSlide(false);
        int index = menu->GetCurrentMenuIndex();
        SetLevelNameField(BTN_LVL_VAL[index]);
        MpManager::GetInstance()->m_unk_8 = BTN_LVL_VAL[index];
        CGameSettings::GetInstance()->m_unk_568 = BTN_LVL_VAL[index];
        FLASH_DBG(8, "ST_ARM_SLIDE index %d", index);
        break;
    }
    case BUTTON_LEVEL_FORWARD: {
        if (!m_unk_10C && !MpManager::GetInstance()->m_unk_4D9) {
            m_unk_FC = false;
            SetEnabledOtherObjects(m_unk_A4, true);
        }
        m_unk_10C = 0;
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!menu->IsSlideingNow()) {
            menu->GoForward(-1);
            int index = menu->GetCurrentMenuIndex();
            SetLevelNameField(BTN_LVL_VAL[index]);
            MpManager::GetInstance()->m_unk_8 = BTN_LVL_VAL[index];
            CGameSettings::GetInstance()->m_unk_568 = BTN_LVL_VAL[index];
            FLASH_DBG(8, "ST_ARM_FORWARD index %d", index);
        } else {
            menu->RefreshMenuButtons();
            FLASH_DBG(8, "ST_ARM_FORWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        break;
    }
    case BUTTON_LEVEL_BACKWARD: {
        if (!m_unk_10C) {
            m_unk_FC = false;
            SetEnabledOtherObjects(m_unk_A4, true);
        }
        m_unk_10C = 0;
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC]);
        if (!menu->IsSlideingNow()) {
            menu->GoBackward(-1);
            int index = menu->GetCurrentMenuIndex();
            SetLevelNameField(BTN_LVL_VAL[index]);
            MpManager::GetInstance()->m_unk_8 = BTN_LVL_VAL[index];
            CGameSettings::GetInstance()->m_unk_568 = BTN_LVL_VAL[index];
            FLASH_DBG(8, "ST_ARM_BACKWARD index %d", index);
        } else {
            menu->RefreshMenuButtons();
            FLASH_DBG(8, "ST_ARM_BACKWARD WONT ACTIVATE PRESSED VIA SLIDE ");
        }
        break;
    }
    case BUTTON_TIME_LIMIT:
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->IsSlideingNow()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(event.m_unk_20));
            button->GoForward();
            int index = button->GetContentIndex();
            MpManager::GetInstance()->m_unk_10 = BTN_TIME_LIMIT_VAL[index];
            CGameSettings::GetInstance()->m_unk_570 = BTN_TIME_LIMIT_VAL[index];
            FLASH_DBG(8, "MP_TIME_LIMIT index %d", index);
        }
        break;
    case BUTTON_SCORE_LIMIT:
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->IsSlideingNow()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(event.m_unk_20));
            button->GoForward();
            int index = button->GetContentIndex();
            MpManager::GetInstance()->m_unk_14 = BTN_SCORE_LIMIT_VAL[index];
            CGameSettings::GetInstance()->m_unk_574 = BTN_SCORE_LIMIT_VAL[index];
            FLASH_DBG(8, "MP_SCORE_LIMIT index %d", index);
        }
        break;
    case BUTTON_PLAYER_LIMIT:
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->IsSlideingNow()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(event.m_unk_20));
            button->GoForward();
            int index = button->GetContentIndex();
            MpManager::GetInstance()->m_unk_18 = BTN_PLAYERL_VAL[index];
            CGameSettings::GetInstance()->m_unk_578 = BTN_PLAYERL_VAL[index];
            FLASH_DBG(8, "MP_PLAYER_LIMIT index %d", index);
        }
        break;
    case BUTTON_AIM_ASSIST:
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->IsSlideingNow()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(event.m_unk_20));
            button->GoForward();
            int index = button->GetContentIndex();
            MpManager::GetInstance()->m_unk_1C = BTN_AIM_ASSIST_VAL[index];
            CGameSettings::GetInstance()->m_unk_57C = BTN_AIM_ASSIST_VAL[index];
            FLASH_DBG(8, "MP_ONLINE_AIM_ASSIST index %d", index);
        }
        break;
    case BUTTON_FRIENDS_ONLY:
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->IsSlideingNow()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FlashMultiTextButton *button = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(event.m_unk_20));
            button->GoForward();
            int index = button->GetContentIndex();
            if (index == 0)
                ShowUnrankedGamesStr(true);
            else if (m_unk_D0)
                ShowUnrankedGamesStr(false);
            MpManager::GetInstance()->m_unk_28 = BTN_FRIENDS_ONLY_VAL[index];
            CGameSettings::GetInstance()->m_unk_580 = BTN_FRIENDS_ONLY_VAL[index];
            FLASH_DBG(8, "MP_ONLINE_FRIENDS idnes %d", index);
        }
        break;
    case BUTTON_CREATE: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm_level", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "MP_ONLINE_ADV_CREATE");
        MpManager::GetInstance()->m_unk_20 = 0;
        MpManager::GetInstance()->m_unk_24 = 0;
        if (!MpManager::GetInstance()->m_unk_4D9)
            XPlayerManager::GetInstance()->m_unk_4->ClearAllRoomAndPlayer(true);

        CLobbyParameterAndQuery *query = new CLobbyParameterAndQuery();
        MpManager::GetInstance();
        while (MpManager::GetInstance()->m_unk_C == ANY)
            MpManager::GetInstance()->m_unk_C = BTN_GAMET_VAL[random(COUNT_OF(BTN_GAMET_VAL))];
        char gameType[20] = {0};
        sprintf(gameType, "%d", MpManager::GetInstance()->m_unk_C);
        query->SetParameterValue(PARAMETER_GAME_TYPE, gameType);

        MpManager::GetInstance();
        while (MpManager::GetInstance()->m_unk_8 == ANY)
            MpManager::GetInstance()->m_unk_8 = BTN_LVL_VAL[random(COUNT_OF(BTN_LVL_VAL))];
        char level[20] = {0};
        sprintf(level, "%d", MpManager::GetInstance()->m_unk_8);
        query->SetParameterValue(PARAMETER_LEVEL, level);

        MpManager::GetInstance();
        while (MpManager::GetInstance()->m_unk_10 == ANY)
            MpManager::GetInstance()->m_unk_10 = BTN_TIME_LIMIT_VAL[random(COUNT_OF(BTN_TIME_LIMIT_VAL))];
        char timeLimit[20] = {0};
        sprintf(timeLimit, "%d", MpManager::GetInstance()->m_unk_10);
        query->SetParameterValue(PARAMETER_TIME_LIMIT, timeLimit);

        MpManager::GetInstance();
        while (MpManager::GetInstance()->m_unk_14 == ANY)
            MpManager::GetInstance()->m_unk_14 = BTN_SCORE_LIMIT_VAL[random(COUNT_OF(BTN_SCORE_LIMIT_VAL))];
        char scoreLimit[20] = {0};
        sprintf(scoreLimit, "%d", MpManager::GetInstance()->m_unk_14);
        query->SetParameterValue(PARAMETER_SCORE_LIMIT, scoreLimit);

        MpManager::GetInstance();
        while (MpManager::GetInstance()->m_unk_1C == ANY)
            MpManager::GetInstance()->m_unk_1C = BTN_AIM_ASSIST_VAL[random(COUNT_OF(BTN_AIM_ASSIST_VAL))];
        char aimAssist[20] = {0};
        sprintf(aimAssist, "%d", MpManager::GetInstance()->m_unk_1C);
        query->SetParameterValue(PARAMETER_AIM_ASSIST, aimAssist);

        char playerLimit[20] = {0};
        sprintf(playerLimit, "%d", MpManager::GetInstance()->m_unk_18);
        query->SetParameterValue(PARAMETER_PLAYER_LIMIT, playerLimit);

        char gameInfo[30] = {0};
        sprintf(gameInfo, "%d|%d|%d|%d|%d|%d|%d|%d",
                MpManager::GetInstance()->m_unk_C, MpManager::GetInstance()->m_unk_8, MpManager::GetInstance()->m_unk_10, MpManager::GetInstance()->m_unk_14,
                MpManager::GetInstance()->m_unk_1C, MpManager::GetInstance()->m_unk_18, MpManager::GetInstance()->m_unk_24, MpManager::GetInstance()->m_unk_28);

        int xp = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
        char playerInfo[20] = {0};
        XP_API_MEMSET(playerInfo, 0, sizeof(playerInfo));
        sprintf(playerInfo, "%d|%d|%d", 0, 0, xp);

        if (MpManager::GetInstance()->m_unk_28 > 0)
            XPlayerManager::GetInstance()->m_unk_4->m__ROOM_INFO->m_unk_C = false;
        else
            XPlayerManager::GetInstance()->m_unk_4->m__ROOM_INFO->m_unk_C = true;
        XPlayerManager::GetInstance()->m_unk_4->m__ROOM_INFO->m_unk_E = MpManager::GetInstance()->m_unk_18;

        if (MpManager::GetInstance()->m_unk_4D9) {
            XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_14, LOBBY_STATE_3);
            XPlayerManager::GetInstance()->m_unk_4->IsHandleEventSetGameParam(gameInfo, query);
        } else {
            XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_4, LOBBY_STATE_3);
            XPlayerManager::GetInstance()->m_unk_4->IsHandleEventCreatRoom(query, gameInfo, playerInfo);
        }
        delete query;

        if (Application::GetInstance()->m_unk_7C == INVITE_PENDING) {
            Application::GetInstance()->m_unk_7C = 0;
            GLLSendInviteMessage();
        }
        MpManager::GetInstance()->m_unk_4DA = false;
        FlashManager::GetInstance()->PushMenu("OnlineConnectToServer", false);
        break;
    }
    case BUTTON_JOIN: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "MP_ONLINE_ADV_JOIN");
        if (XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery) {
            delete XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery;
            XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery = NULL;
        }
        XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery = new CLobbyParameterAndQuery();

            if (MpManager::GetInstance()->m_unk_C != ANY) {
            char gameType[20] = {0};
            sprintf(gameType, "%d", MpManager::GetInstance()->m_unk_C);
            XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery->AddQueryCondition(PARAMETER_GAME_TYPE, COMPARE_EQUAL, gameType);
        }
        if (MpManager::GetInstance()->m_unk_8 != ANY) {
            char level[20] = {0};
            sprintf(level, "%d", MpManager::GetInstance()->m_unk_8);
            XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery->AddQueryCondition(PARAMETER_LEVEL, COMPARE_EQUAL, level);
        }
        if (MpManager::GetInstance()->m_unk_10 != ANY) {
            char timeLimit[20] = {0};
            sprintf(timeLimit, "%d", MpManager::GetInstance()->m_unk_10);
            XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery->AddQueryCondition(PARAMETER_TIME_LIMIT, COMPARE_EQUAL, timeLimit);
        }
        if (MpManager::GetInstance()->m_unk_14 != ANY) {
            char scoreLimit[20] = {0};
            sprintf(scoreLimit, "%d", MpManager::GetInstance()->m_unk_14);
            XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery->AddQueryCondition(PARAMETER_SCORE_LIMIT, COMPARE_EQUAL, scoreLimit);
        }
        if (MpManager::GetInstance()->m_unk_1C != ANY) {
            char aimAssist[20] = {0};
            sprintf(aimAssist, "%d", MpManager::GetInstance()->m_unk_1C);
            XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery->AddQueryCondition(PARAMETER_AIM_ASSIST, COMPARE_EQUAL, aimAssist);
        }

        char playerLimit[20] = {0};
        sprintf(playerLimit, "%d", MpManager::GetInstance()->m_unk_18);
        XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery->AddQueryCondition(PARAMETER_PLAYER_LIMIT, COMPARE_AT_MOST, playerLimit);
        FlashManager::GetInstance()->PushMenu("OnlineServerList", false);
        break;
    }
    case BUTTON_RESET:
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->IsSlideingNow()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FLASH_DBG(8, "MP_ONLINE_RESET");
            ResetScreen();
        }
        GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        break;
    case BUTTON_BACK:
        if (!static_cast<FlashArrowMenu *>(m_unk_5C[m_unk_CC])->IsSlideingNow()) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FLASH_DBG(8, "BACK");
            if (MpManager::GetInstance()->m_unk_4D9) {
                XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_18, LOBBY_STATE_3);
                XPlayerManager::GetInstance()->m_unk_4->IsHandleEventLeaveRoom();
                MpManager::GetInstance()->m_unk_4D9 = false;
            }
            if (Application::GetInstance()->m_unk_7C == INVITE_PENDING)
                Application::GetInstance()->m_unk_7C = 0;
            FlashManager::GetInstance()->PopMenu(false);
        } else {
            GetFlashEventManager()->GetObject(event.m_unk_20)->SetState(0);
        }
        break;
    }
}

void OnlineAdvancedMenu::GotFocus()
{
    MenuState::GotFocus();
    m_unk_C8 = 1;
    FlashManager::GetInstance();
    GetFlashEventManager()->SetHandler(this);

    for (int i = 0; i < m_unk_5C.size(); ++i) {
        if (IsArrowMenu(m_unk_5C[i])) {
            FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(m_unk_5C[i]);
            menu->AddMenuBtnsForEvents();
            m_unk_CC = i;
            SetLevelNameField(BTN_LVL_VAL[menu->GetCurrentMenuIndex()]);
            menu->RefreshMenuButtons();
        }

        if (m_unk_5C[i]->m_unk_8 == BUTTON_GAME_TYPE) {
            ShowGameTypeIcons(static_cast<FlashMultiTextButton *>(m_unk_5C[i])->GetContentIndex());
            m_unk_5C[i]->SetState(0);
        } else if (m_unk_5C[i]->m_unk_8 == BUTTON_UNUSED) {
            static_cast<FlashButton *>(m_unk_5C[i])->SetVisible(false);
            static_cast<FlashButton *>(m_unk_5C[i])->SetEnable(false);
        } else {
            m_unk_5C[i]->SetState(0);
        }
    }

    if (!m_unk_D0)
        m_unk_D4.SetVisible(false);

    char text[1024];
    GXCharToChar(text, GetString(814), false);
    FlashManager::GetInstance()->SetText("txt_select_map_online", text, false);

    SetMultiplayerValues();
    if (MpManager::GetInstance()->m_unk_4D9)
        EnableGameCustomization(false);

    if (Application::GetInstance()->m_unk_7C == INVITE_PENDING) {
        FlashButton *button = static_cast<FlashButton *>(GetFlashEventManager()->GetObject(BUTTON_JOIN));
        button->SetEnable(false);
        button->SetVisible(false);
    }

    CGameSettings::GetInstance()->m_unk_68 = 0;
    m_unk_108 = COLUMN_OPTIONS;
    m_unk_100 = 9;
    m_unk_104 = 0;
    m_unk_10C = 0;
    m_unk_110->SetVisible(false);
}

void OnlineAdvancedMenu::SetMultiplayerValues()
{
    CGameSettings *settings = CGameSettings::GetInstance();
    int gameType = settings->m_unk_56C;
    int level = settings->m_unk_568;
    int timeLimit = settings->m_unk_570;
    int scoreLimit = settings->m_unk_574;
    int aimAssist = settings->m_unk_57C;
    int playerLimit = settings->m_unk_578;

    if (MpManager::GetInstance()->m_unk_4D9) {
        sscanf(XPlayerManager::GetInstance()->m_unk_4->m__ROOM_INFO->m_unk_20, "%d|%d|%d|%d|%d|%d|%d|%d",
               &MpManager::GetInstance()->m_unk_C, &MpManager::GetInstance()->m_unk_8, &MpManager::GetInstance()->m_unk_10, &MpManager::GetInstance()->m_unk_14,
               &MpManager::GetInstance()->m_unk_1C, &MpManager::GetInstance()->m_unk_18, &MpManager::GetInstance()->m_unk_24, &MpManager::GetInstance()->m_unk_28);
        gameType = MpManager::GetInstance()->m_unk_C;
        level = MpManager::GetInstance()->m_unk_8;
        timeLimit = MpManager::GetInstance()->m_unk_10;
        scoreLimit = MpManager::GetInstance()->m_unk_14;
        aimAssist = MpManager::GetInstance()->m_unk_1C;
        playerLimit = MpManager::GetInstance()->m_unk_18;
    }

    bool typeFound = false;
    for (int i = 0; i < COUNT_OF(BTN_GAMET_VAL); ++i) {
        if (BTN_GAMET_VAL[i] == gameType) {
            static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_GAME_TYPE))->SetDesiredIndex(i);
            ShowGameTypeIcons(i);
            MpManager::GetInstance()->m_unk_C = gameType;
            typeFound = true;
            break;
        }
    }
    if (!typeFound) {
        int index = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_GAME_TYPE))->GetContentIndex();
        MpManager::GetInstance()->m_unk_C = BTN_GAMET_VAL[index];
    }

    bool levelFound = false;
    for (int i = 0; i < COUNT_OF(BTN_LVL_VAL); ++i) {
        if (BTN_LVL_VAL[i] == level) {
            FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(SLIDER_LEVEL));
            menu->SetWantedContent(i);
            menu->RefreshMenuButtons();
            SetLevelNameField(level);
            MpManager::GetInstance()->m_unk_8 = level;
            levelFound = true;
            break;
        }
    }
    if (!levelFound) {
        int index = static_cast<FlashArrowMenu *>(GetFlashEventManager()->GetObject(SLIDER_LEVEL))->GetCurrentMenuIndex();
        MpManager::GetInstance()->m_unk_8 = BTN_LVL_VAL[index];
    }

    bool timeFound = false;
    for (int i = 0; i < COUNT_OF(BTN_TIME_LIMIT_VAL); ++i) {
        if (BTN_TIME_LIMIT_VAL[i] == timeLimit) {
            static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_TIME_LIMIT))->SetDesiredIndex(i);
            MpManager::GetInstance()->m_unk_10 = timeLimit;
            timeFound = true;
            break;
        }
    }
    if (!timeFound) {
        int index = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_TIME_LIMIT))->GetContentIndex();
        MpManager::GetInstance()->m_unk_10 = BTN_TIME_LIMIT_VAL[index];
    }

    bool scoreFound = false;
    for (int i = 0; i < COUNT_OF(BTN_SCORE_LIMIT_VAL); ++i) {
        if (BTN_SCORE_LIMIT_VAL[i] == scoreLimit) {
            static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_SCORE_LIMIT))->SetDesiredIndex(i);
            MpManager::GetInstance()->m_unk_14 = scoreLimit;
            scoreFound = true;
            break;
        }
    }
    if (!scoreFound) {
        int index = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_SCORE_LIMIT))->GetContentIndex();
        MpManager::GetInstance()->m_unk_14 = BTN_SCORE_LIMIT_VAL[index];
    }

    bool playersFound = false;
    for (int i = 0; i < COUNT_OF(BTN_PLAYERL_VAL); ++i) {
        if (BTN_PLAYERL_VAL[i] == playerLimit) {
            static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_PLAYER_LIMIT))->SetDesiredIndex(i);
            MpManager::GetInstance()->m_unk_18 = playerLimit;
            playersFound = true;
            break;
        }
    }
    if (!playersFound) {
        int index = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_PLAYER_LIMIT))->GetContentIndex();
        MpManager::GetInstance()->m_unk_18 = BTN_PLAYERL_VAL[index];
    }

    bool aimFound = false;
    for (int i = 0; i < COUNT_OF(BTN_AIM_ASSIST_VAL); ++i) {
        if (BTN_AIM_ASSIST_VAL[i] == aimAssist) {
            static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_AIM_ASSIST))->SetDesiredIndex(i);
            MpManager::GetInstance()->m_unk_1C = aimAssist;
            aimFound = true;
            break;
        }
    }
    if (!aimFound) {
        int index = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_AIM_ASSIST))->GetContentIndex();
        MpManager::GetInstance()->m_unk_1C = BTN_AIM_ASSIST_VAL[index];
    }

    int friendsOnly = CGameSettings::GetInstance()->m_unk_580;
    bool friendsFound = false;
    for (int i = 0; i < COUNT_OF(BTN_FRIENDS_ONLY_VAL); ++i) {
        if (BTN_FRIENDS_ONLY_VAL[i] == friendsOnly) {
            static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_FRIENDS_ONLY))->SetDesiredIndex(i);
            MpManager::GetInstance()->m_unk_28 = friendsOnly;
            friendsFound = true;
            break;
        }
    }
    if (!friendsFound) {
        int index = static_cast<FlashMultiTextButton *>(GetFlashEventManager()->GetObject(BUTTON_FRIENDS_ONLY))->GetContentIndex();
        MpManager::GetInstance()->m_unk_28 = BTN_FRIENDS_ONLY_VAL[index];
    }
}

OnlineAdvancedMenu::OnlineAdvancedMenu()
    : MenuState("OnlineAdvancedMenu"),
      m_unk_CC(-1),
      m_unk_D0(false)
{
    m_unk_90.push_back(14);

    m_unk_5C.push_back(new FlashButton(
        "btn_online_create", BUTTON_CREATE, "txt_create_local", 269, false, false));

    std::vector<int> texts;
    texts.clear();
    texts.push_back(737);
    texts.push_back(606);
    texts.push_back(605);
    FlashMultiTextButton *button = new FlashMultiTextButton(
        "btn_gametype_online", BUTTON_GAME_TYPE, "txt_mode_online", texts, 0, true);
    m_unk_5C.push_back(button);
    MpManager::GetInstance()->m_unk_C = ANY;

    texts.clear();
    texts.push_back(303);
    texts.push_back(304);
    texts.push_back(309);
    texts.push_back(314);
    texts.push_back(319);
    button = new FlashMultiTextButton(
        "btn_timelimit_online", BUTTON_TIME_LIMIT, "txt_tlo", texts, 2, true);
    m_unk_5C.push_back(button);
    MpManager::GetInstance()->m_unk_10 = 10;

    texts.clear();
    texts.push_back(302);
    texts.push_back(293);
    texts.push_back(294);
    texts.push_back(297);
    texts.push_back(301);
    texts.push_back(291);
    button = new FlashMultiTextButton(
        "btn_scorelimit_online", BUTTON_SCORE_LIMIT, "txt_slo", texts, 0, true);
    m_unk_5C.push_back(button);
    MpManager::GetInstance()->m_unk_14 = ANY;

    texts.clear();
    texts.push_back(1179);
    texts.push_back(1178);
    texts.push_back(1177);
    button = new FlashMultiTextButton(
        "btn_aimassist_online", BUTTON_AIM_ASSIST, "txt_aa", texts, 1, true);
    m_unk_5C.push_back(button);
    MpManager::GetInstance()->m_unk_1C = 0;

    texts.clear();
    texts.push_back(288);
    texts.push_back(289);
    texts.push_back(290);
    texts.push_back(1167);
    texts.push_back(1168);
    texts.push_back(1169);
    texts.push_back(1170);
    texts.push_back(1171);
    texts.push_back(1172);
    texts.push_back(1173);
    texts.push_back(1174);
    button = new FlashMultiTextButton(
        "btn_players_online", BUTTON_PLAYER_LIMIT, "txt_plo", texts, texts.size() - 1, false);
    m_unk_5C.push_back(button);
    MpManager::GetInstance()->m_unk_18 = 12;

    texts.clear();
    texts.push_back(1181);
    texts.push_back(1182);
    button = new FlashMultiTextButton(
        "btn_friendsonly_online", BUTTON_FRIENDS_ONLY, "txt_fo", texts, 1, true);
    m_unk_5C.push_back(button);

    m_unk_5C.push_back(new FlashButton("btn_online_join", BUTTON_JOIN, "txt_join", 818, false, false));

    std::vector<std::string> levels;
    levels.push_back("btn_level05mp_online");
    levels.push_back("btn_level03mp_online");
    levels.push_back("btn_level01mp_online");
    levels.push_back("btn_level02mp_online");
    levels.push_back("btn_level04mp_online");
    FlashEventableObject *object = new FlashArrowMenu(
        "btn_arrow_right_online", BUTTON_LEVEL_FORWARD, "btn_arrow_left_online", BUTTON_LEVEL_BACKWARD,
        levels, 20, 0, true, SLIDER_LEVEL, false);
    m_unk_5C.push_back(object);
    MpManager::GetInstance()->m_unk_8 = ANY;

    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false));

    m_unk_110 = new FlashCharacter("map_hightlight2", false);
    MpManager::GetInstance()->m_unk_28 = 0;
    m_unk_D4 = FlashCharacter("txt_unranked", false);
}

void OnlineAdvancedMenu::HandleKeyboardEvent(EvKeyboard *event)
{
    if (!event->m_pressed)
        return;

    switch (event->m_keycode) {
    case KEY_UP:
        if (m_unk_FC)
            break;
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusUpperControl();
        break;
    case KEY_DOWN:
        if (m_unk_FC)
            break;
        VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FocusLowerControl();
        break;
    case KEY_RIGHT:
        if (m_unk_FC) {
            m_unk_10C = 1;
            FlashEventableObject *button = GetFlashEventManager()->GetObject(BUTTON_LEVEL_FORWARD);
            DoClickOnButton(button);
        } else {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FocusRightControl();
        }
        break;
    case KEY_LEFT:
        if (m_unk_FC) {
            m_unk_10C = 1;
            FlashEventableObject *button = GetFlashEventManager()->GetObject(BUTTON_LEVEL_BACKWARD);
            DoClickOnButton(button);
        } else {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            FocusLeftControl();
        }
        break;
    case KEY_RETURN:
    case KEY_SPACE:
        if (m_unk_A4 < 0 || m_unk_A4 > (int)m_unk_5C.size() - 1 || m_unk_5C.size() == 0)
            break;
        if (IsArrowMenu(m_unk_5C[m_unk_A4])) {
            VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            if (!m_unk_FC) {
                m_unk_FC = true;
                m_unk_110->GotoFrame("start", true);
                SetEnabledOtherObjects(m_unk_A4, false);
            } else {
                m_unk_FC = false;
                SetEnabledOtherObjects(m_unk_A4, true);
            }
        } else {
            DoClickOnButton(m_unk_5C[m_unk_A4]);
        }
        break;
    case KEY_ESCAPE:
        if (m_unk_FC) {
            VoxSoundManager::GetInstance()->Play("sfx_tap_continue", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
            SetEnabledOtherObjects(m_unk_A4, true);
            m_unk_FC = false;
            m_unk_10C = 0;
        } else if (m_flashEventableObject) {
            DoClickOnButton(m_flashEventableObject);
        }
        break;
    }
}

void OnlineAdvancedMenu::Update()
{
    MenuState::Update();
    if (UpdateLobbyConnectionStatus())
        return;

    if (m_unk_C8 == 1)
        ShowTexts();

    if (m_unk_A4 > -1 && m_unk_A4 < (int)m_unk_5C.size() && IsArrowMenu(m_unk_5C[m_unk_A4]))
        m_unk_110->SetVisible(true);
    else
        m_unk_110->SetVisible(false);
}

void OnlineAdvancedMenu::HandleMouseMoveEvent(const SEventInfo &event)
{
    if (event.m_weaponSwitcher->m_unk_C != OBJECT_ARROW_MENU
        && event.m_unk_20 != BUTTON_LEVEL_FORWARD
        && event.m_unk_20 != BUTTON_LEVEL_BACKWARD)
        MenuState::HandleMouseMoveEvent(event);
}

OnlineAdvancedMenu::~OnlineAdvancedMenu()
{
}

void OnlineAdvancedMenu::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(0);
}

void OnlineAdvancedMenu::ShowTexts()
{
    FlashManager *manager = FlashManager::GetInstance();
    manager->SetVisible("btn_next", false, false);

    char text[1024];
    GXCharToChar(text, GetString(805), false);
    manager->SetText("txt_online_create", text, false);
    manager->SetVisible("btn_online_create", true, false);

    GXCharToChar(text, GetString(818), false);
    manager->SetText("txt_join", text, false);
    manager->SetVisible("btn_online_join", true, false);
}

void OnlineAdvancedMenu::ResetScreen()
{
    for (int index = 0; index < m_unk_5C.size(); ++index) {
        FlashEventableObject *object = m_unk_5C[index];
        if (object->m_unk_C == OBJECT_ARROW_MENU) {
            FlashArrowMenu *menu = static_cast<FlashArrowMenu *>(object);
            if (menu->GetCurrentMenuIndex() > 0) {
                menu->InitMenu(true, false, true);
                SetLevelNameField(menu->GetCurrentMenuIndex());
            }
        } else if (object->m_unk_C == OBJECT_MULTI_TEXT_BUTTON) {
            static_cast<FlashMultiTextButton *>(object)->SetDesiredIndex(0);
        }
    }

    ShowUnrankedGamesStr(false);
    ShowGameTypeIcons(0);
}

void OnlineAdvancedMenu::SetLevelNameField(int level)
{
    int nameId = 1309;
    if (level != ANY)
        nameId = GetIGMLevelInfoMP(level)->m_nameId;

    char text[1024];
    GXCharToChar(text, GetString(nameId), false);
    FlashManager::GetInstance()->SetText("txt_mapname_online", text, false);
}

void OnlineAdvancedMenu::ShowUnrankedGamesStr(bool show)
{
    if (m_unk_D0) {
        if (!show) {
            m_unk_D4.SetVisible(false);
            m_unk_D0 = false;
        }
    } else if (show) {
        char text[1024];
        GXCharToChar(text, GetString(810), false);
        m_unk_D4.SetText(text, false);
        m_unk_D4.SetVisible(true);
        m_unk_D0 = true;
    }
}

void OnlineAdvancedMenu::ShowGameTypeIcons(int gameType)
{
    if (gameType == 0) {
        FlashManager::GetInstance()->SetVisible("freefa_online", false, false);
        FlashManager::GetInstance()->SetVisible("teamdm_online", false, false);
    } else if (gameType == 1) {
        FlashManager::GetInstance()->SetVisible("freefa_online", true, false);
        FlashManager::GetInstance()->SetVisible("teamdm_online", false, false);
    } else if (gameType == 2) {
        FlashManager::GetInstance()->SetVisible("freefa_online", false, false);
        FlashManager::GetInstance()->SetVisible("teamdm_online", true, false);
    }
}

void OnlineAdvancedMenu::EnableGameCustomization(bool enabled)
{
    FlashButton *button = static_cast<FlashButton *>(GetFlashEventManager()->GetObject(BUTTON_GAME_TYPE));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(GetFlashEventManager()->GetObject(BUTTON_TIME_LIMIT));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(GetFlashEventManager()->GetObject(BUTTON_SCORE_LIMIT));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(GetFlashEventManager()->GetObject(BUTTON_AIM_ASSIST));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(GetFlashEventManager()->GetObject(BUTTON_PLAYER_LIMIT));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(GetFlashEventManager()->GetObject(BUTTON_FRIENDS_ONLY));
    button->SetEnable(enabled);

    button = static_cast<FlashButton *>(GetFlashEventManager()->GetObject(BUTTON_JOIN));
    button->SetEnable(enabled);
    button->SetVisible(enabled);
}

void OnlineAdvancedMenu::SetEnabledOtherObjects(int focused, bool enabled)
{
    for (int index = 0; index < static_cast<int>(m_unk_5C.size()); ++index) {
        if (index != focused)
            m_unk_5C[index]->SetState(!enabled);
    }
}

void OnlineAdvancedMenu::FocusLeftControl()
{
    int current = m_unk_A4;
    int target;

    if (m_unk_108 == COLUMN_OPTIONS) {
        m_unk_104 = current;
        m_unk_108 = COLUMN_BACK;
        target = 7;
    } else if (m_unk_108 == COLUMN_LEVEL) {
        m_unk_100 = current;
        target = m_unk_104;
        m_unk_108 = COLUMN_OPTIONS;
    } else if (m_unk_108 == COLUMN_BACK) {
        target = m_unk_100;
        m_unk_108 = COLUMN_LEVEL;
    } else {
        return;
    }

    if (m_unk_A4 != target)
        FocusButton(target);
}

void OnlineAdvancedMenu::FocusRightControl()
{
    int current = m_unk_A4;
    int target;

    if (m_unk_108 == COLUMN_OPTIONS) {
        m_unk_104 = current;
        target = m_unk_100;
        m_unk_108 = COLUMN_LEVEL;
    } else if (m_unk_108 == COLUMN_LEVEL) {
        m_unk_100 = current;
        m_unk_108 = COLUMN_BACK;
        target = 7;
    } else if (m_unk_108 == COLUMN_BACK) {
        target = m_unk_104;
        m_unk_108 = COLUMN_OPTIONS;
    } else {
        return;
    }

    if (m_unk_A4 != target)
        FocusButton(target);
}

void OnlineAdvancedMenu::FocusLowerControl()
{
    int current = m_unk_A4;
    int target;

    if (m_unk_108 == COLUMN_OPTIONS) {
        target = current + 1;
        if (target > 6)
            target = 0;
    } else if (m_unk_108 == COLUMN_LEVEL) {
        target = current + 1;
        if (target >= 10)
            target = 8;
    } else {
        return;
    }

    if (m_unk_A4 != target)
        FocusButton(target);
}

void OnlineAdvancedMenu::FocusUpperControl()
{
    int current = m_unk_A4;
    int target;

    if (m_unk_108 == COLUMN_OPTIONS) {
        target = current - 1;
        if (target < 0)
            target = 6;
    } else if (m_unk_108 == COLUMN_LEVEL) {
        target = current - 1;
        if (target <= 7)
            target = 9;
    } else {
        return;
    }

    if (m_unk_A4 != target)
        FocusButton(target);
}

bool OnlineAdvancedMenu::Notify(const MenuWidget *, int)
{
    return true;
}

}
