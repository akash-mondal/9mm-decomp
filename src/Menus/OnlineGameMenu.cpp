#include "glitch/ps/PSConstants.h"
#include "Menus/OnlineGameMenu.h"
#include "Menus/MainMenuConfirm.h"
#include "game/Application.h"
#include "game/CGLLive.h"
#include "game/CGameSettings.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GLXPlayerLogin.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerLeaderBoard.h"
#include "game/XPlayerManager.h"
#include "game/_ROOM_INFO.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/ITexture.h"

void FLASH_DBG(int, char *, ...);
void GXCharToChar(char *, const char *, bool);
void FormatNumber(char *, int, int, bool);
int random(int);
extern "C" void XP_API_MEMSET(void *, int, unsigned int);
enum
{
    LATEST_JOIN_SECONDS_PER_MINUTE = 20,
    MAX_XP = 817199,
    MAX_SHOWN_XP = 999999,
    MAX_RANKED_LEVEL = 72
};
enum ButtonId
{
    BUTTON_BACK = 0x104,
    BUTTON_FREE_FOR_ALL = 0x1a6,
    BUTTON_TEAM_DEATHMATCH = 0x1a7,
    BUTTON_ADVANCED = 0x1a9,
    BUTTON_JOIN_FRIENDS = 0x1aa,
    BUTTON_LEADERBOARD = 0x1d2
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
void OnlineGameMenu::Update()
{
    MenuState::Update();
    if (UpdateLobbyConnectionStatus())
        return;

    int position = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardPosition();
    int xp = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
    int matches = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardMatches();
    int kills = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardKills();
    int deaths = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardDeaths();
    std::string name = XPlayerManager::GetInstance()->m_userName;
    if (name == "")
        name = FlashManager::GetInstance()->m_unk_288;
    int total = kills + deaths;
    SetDataFields(name, position, xp, matches, kills, deaths, total != 0 ? kills * 100 / total : 0);
    if (m_unk_C1)
        OnQuickPlayStarted();
}
}

namespace Menus {
OnlineGameMenu::OnlineGameMenu()
    : MenuState("OnlineGameMenu"), m_unk_C1(false), m_unk_C2(false)
{
    m_unk_90.push_back(6);
    m_unk_5C.push_back(new FlashButton("btn_freefa", BUTTON_FREE_FOR_ALL, "txt_freefa", 0x25e, false, false));
    m_unk_5C.push_back(new FlashButton("btn_teamdm", BUTTON_TEAM_DEATHMATCH, "txt_teamdm", 0x25d, false, false));
    m_unk_5C.push_back(new FlashButton("btn_customgame", BUTTON_ADVANCED, "txt_customgame", 0x260, true, true));
    m_unk_5C.push_back(new FlashButton("btn_leaderboard", BUTTON_LEADERBOARD, "txt_leaderboard", 0x261, true, true));
    m_unk_5C.push_back(new FlashButton("btn_friends", BUTTON_JOIN_FRIENDS, "txt_friends", 0x262, false, false));
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 0x2fc, false, false));
    InitFlashCharacters();
}
}

namespace Menus {
void OnlineGameMenu::InitFlashCharacters()
{
    m_unk_C4.push_back(FlashCharacter("txt_player_name", false));
    m_unk_C4.push_back(FlashCharacter("txt_level", false));
    m_unk_C4.push_back(FlashCharacter("txt_xp", false));
    m_unk_C4.push_back(FlashCharacter("txt_xp_data", false));
    m_unk_C4.push_back(FlashCharacter("txt_matches", false));
    m_unk_C4.push_back(FlashCharacter("txt_matches_data", false));
    m_unk_C4.push_back(FlashCharacter("txt_kills", false));
    m_unk_C4.push_back(FlashCharacter("txt_kills_data", false));
    m_unk_C4.push_back(FlashCharacter("txt_deaths", false));
    m_unk_C4.push_back(FlashCharacter("txt_deaths_data", false));
    m_unk_C4.push_back(FlashCharacter("txt_kdratio", false));
    m_unk_C4.push_back(FlashCharacter("txt_kdratio_data", false));
    m_unk_C4.push_back(FlashCharacter("txt_rang", false));
    m_unk_C4.push_back(FlashCharacter("txt_position", false));
    m_unk_C4.push_back(FlashCharacter("txt_position_data", false));

    // The icons are named rang_icon_01 to rang_icon_15.
    std::string iconName;
    for (int i = 0; i < 15; ++i) {
        if (i < 9) {
            iconName = "rang_icon_0" + IntToString(i + 1);
            m_unk_D0.push_back(FlashCharacter(iconName.c_str(), false));
        } else {
            iconName = "rang_icon_" + IntToString(i + 1);
            m_unk_D0.push_back(FlashCharacter(iconName.c_str(), false));
        }
    }
}
}

namespace Menus {
void OnlineGameMenu::SetDataFields(std::string name, int position, int xp, int matches, int kills, int deaths, int ratio)
{
    std::string text;
    char number[64];
    int level = MpManager::GetInstance()->MP_GetPlayerLevel(xp);
    m_unk_C4[0].SetText(name.c_str(), true);
    m_unk_C4[0].SetVisible(true);
    SetPlayerLevel(level);
    SetXpBar(xp);
    HideAllRankIcons();
    SetRankIcon(level);
    FormatNumber(number, xp > MAX_SHOWN_XP ? MAX_SHOWN_XP : xp, 63, true);
    m_unk_C4[3].SetText(number, true);
    m_unk_C4[3].SetVisible(true);
    FormatNumber(number, position, 63, true);
    m_unk_C4[14].SetText(number, true);
    m_unk_C4[14].SetVisible(true);
    FormatNumber(number, matches, 63, true);
    m_unk_C4[5].SetText(number, true);
    m_unk_C4[5].SetVisible(true);
    FormatNumber(number, kills, 63, true);
    m_unk_C4[7].SetText(number, true);
    m_unk_C4[7].SetVisible(true);
    FormatNumber(number, deaths, 63, true);
    m_unk_C4[9].SetText(number, true);
    m_unk_C4[9].SetVisible(true);
    text = IntToString(ratio);
    m_unk_C4[11].SetText((text + "%").c_str(), true);
    m_unk_C4[11].SetVisible(true);
}
}

namespace Menus {
void OnlineGameMenu::SetPlayerLevel(int level)
{
    std::string text;
    char buffer[512];
    GXCharToChar(buffer, GetString(758), false);
    text = buffer;
    text += " ";
    text += IntToString(level);
    m_unk_C4[1].SetText(text.c_str(), true);
    m_unk_C4[1].SetVisible(true);
}
}

namespace Menus {
void OnlineGameMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
        m_eventInfo = event;
    if (!AllButtonsReady())
        return;
    m_eventInfo.m_unk_4 = 0;
    if (event.m_unk_C != 2)
        return;

    switch (event.m_unk_20) {
    case BUTTON_FREE_FOR_ALL: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "FREE_FOR_ALL");
        MpManager::GetInstance()->m_unk_C = 1;
        if (CLobbyParameterAndQuery *oldQuery = XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery) {
            delete oldQuery;
            XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery = 0;
        }
        XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery = new CLobbyParameterAndQuery;
        char gameType[20] = {0};
        sprintf(gameType, "%d", MpManager::GetInstance()->m_unk_C);
        XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery->AddQueryCondition(
            0, static_cast<compareOptT>(2), gameType);
        XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_6, LOBBY_STATE_3);
        XPlayerManager::GetInstance()->m_unk_4->IsHandleEventFilterRoom_Condition();
        m_unk_C1 = true;
        break;
    }

    case BUTTON_TEAM_DEATHMATCH: {
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "TEAM_DM");
        MpManager::GetInstance()->m_unk_C = 2;
        if (CLobbyParameterAndQuery *oldQuery = XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery) {
            delete oldQuery;
            XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery = 0;
        }
        XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery = new CLobbyParameterAndQuery;
        char gameType[20] = {0};
        sprintf(gameType, "%d", MpManager::GetInstance()->m_unk_C);
        XPlayerManager::GetInstance()->m_unk_4->m_roomFilter.m_lobbyParameterAndQuery->AddQueryCondition(
            0, static_cast<compareOptT>(2), gameType);
        XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_6, LOBBY_STATE_3);
        XPlayerManager::GetInstance()->m_unk_4->IsHandleEventFilterRoom_Condition();
        m_unk_C1 = true;
        break;
    }

    case BUTTON_LEADERBOARD:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "LEADERBOARD");
        FlashManager::GetInstance()->PushMenu("LeaderBoardMenu", false);
        break;

    case BUTTON_ADVANCED:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FlashManager::GetInstance()->PushMenu("OnlineAdvancedMenu", false);
        break;

    case BUTTON_JOIN_FRIENDS:
        VoxSoundManager::GetInstance()->Play("sfx_menu_confirm", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        FLASH_DBG(8, "MP_ONLINE_INVITE_FRIENDS");
        FlashManager::GetInstance()->PushMenu("OnlineJoinFriendsMenu", false);
        break;

    case BUTTON_BACK:
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        m_unk_C2 = true;
        XPlayerManager::GetInstance()->m_cglLive->IsHandleEventBack(true);
        if (CLobbySkin *lobby = XPlayerManager::GetInstance()->m_unk_4) {
            lobby->SetOnlineState(static_cast<LobbyState>(26), static_cast<LobbyState>(27));
            XPlayerManager::GetInstance()->m_unk_4->IsHandleDisconnect();
            if (COnline *online = XPlayerManager::GetInstance()->m_online) {
                delete online;
                XPlayerManager::GetInstance()->m_online = 0;
            }
            if (CLobbySkin *skin = XPlayerManager::GetInstance()->m_unk_4) {
                delete skin;
                XPlayerManager::GetInstance()->m_unk_4 = 0;
            }
        }
        FLASH_DBG(8, "BACK OLINE GAME MENU");
        FlashManager::GetInstance()->PopMenu(false);
        break;

    default:
        break;
    }
}
}

namespace Menus {
void OnlineGameMenu::OnQuickPlayStarted()
{
    if (XPlayerManager::GetInstance()->m_unk_4->GetOnlineState() != 10)
        return;

    const int roomCount = XPlayerManager::GetInstance()->m_unk_4->m_unk_158;

    if (Application::GetInstance()->m_unk_7C == 2) {
        if (roomCount > 0) {
            int xp = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
            char playerInfo[20] = {0};
            XP_API_MEMSET(playerInfo, 0, sizeof(playerInfo));
            sprintf(playerInfo, "%d|%d|%d", 0, 0, xp);
            XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_12, LOBBY_STATE_3);
            XPlayerManager::GetInstance()->m_unk_4->IsHandleEventJoinRoom(0, 3, playerInfo);
            MpManager::GetInstance()->m_unk_4DA = true;
            FlashManager::GetInstance()->PushMenu("OnlineConnectToServer", false);
        } else {
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(21);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        }
        Application::GetInstance()->m_unk_7C = 0;
        return;
    }

    if (roomCount > 0) {
        // Join the first game that has not yet used up a third of its time limit (in minutes).
        for (int i = 0; i < roomCount; ++i) {
            int gameType, map, timeLimit, killLimit, mode, maxPlayers, option1, option2;
            sscanf(XPlayerManager::GetInstance()->m_unk_4->m_unk_150[i]->m_unk_20, "%d|%d|%d|%d|%d|%d",
                   &gameType, &map, &timeLimit, &killLimit, &mode, &maxPlayers, &option1, &option2);
            XPlayerManager *manager = XPlayerManager::GetInstance();
            if (manager->m_unk_4->m_unk_150[i]->m_unk_10 < timeLimit * LATEST_JOIN_SECONDS_PER_MINUTE) {
                int xp = manager->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
                char playerInfo[20] = {0};
                XP_API_MEMSET(playerInfo, 0, sizeof(playerInfo));
                sprintf(playerInfo, "%d|%d|%d", 0, 0, xp);
                XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_12, LOBBY_STATE_3);
                XPlayerManager::GetInstance()->m_unk_4->IsHandleEventJoinRoom(i, 3, playerInfo);
                MpManager::GetInstance()->m_unk_4DA = true;
                FlashManager::GetInstance()->PushMenu("OnlineConnectToServer", false);
                return;
            }
        }
    }

    // No room fits: create one with random settings.
    const int randomMap = random(4);
    MpManager::GetInstance()->m_unk_8 = randomMap;
    const int randomTime = random(2);
    MpManager::GetInstance()->m_unk_10 = randomTime == 0 ? 5 : 10;
    const int randomKills = random(3);
    MpManager::GetInstance()->m_unk_14 = randomKills == 0 ? 0 : (randomKills == 1 ? 10 : 15);
    MpManager::GetInstance()->m_unk_18 = 12;
    const int randomMode = random(2);
    MpManager::GetInstance()->m_unk_1C = randomMode;
    MpManager::GetInstance()->m_unk_20 = 0;
    MpManager::GetInstance()->m_unk_24 = 0;
    MpManager::GetInstance()->m_unk_28 = 0;
    XPlayerManager::GetInstance()->m_unk_4->ClearAllRoomAndPlayer(true);

    CLobbyParameterAndQuery *parameters = new CLobbyParameterAndQuery;
    char gameType[20] = {0};
    sprintf(gameType, "%d", MpManager::GetInstance()->m_unk_C);
    parameters->SetParameterValue(0, gameType);
    char map[20] = {0};
    sprintf(map, "%d", MpManager::GetInstance()->m_unk_8);
    parameters->SetParameterValue(1, map);
    char timeLimit[20] = {0};
    sprintf(timeLimit, "%d", MpManager::GetInstance()->m_unk_10);
    parameters->SetParameterValue(2, timeLimit);
    char killLimit[20] = {0};
    sprintf(killLimit, "%d", MpManager::GetInstance()->m_unk_14);
    parameters->SetParameterValue(3, killLimit);
    char mode[20] = {0};
    sprintf(mode, "%d", MpManager::GetInstance()->m_unk_1C);
    parameters->SetParameterValue(4, mode);
    char maxPlayers[20] = {0};
    sprintf(maxPlayers, "%d", MpManager::GetInstance()->m_unk_18);
    parameters->SetParameterValue(5, maxPlayers);

    char gameInfo[30] = {0};
    MpManager *game = MpManager::GetInstance();
    sprintf(gameInfo, "%d|%d|%d|%d|%d|%d|%d|%d", game->m_unk_C, game->m_unk_8, game->m_unk_10,
            game->m_unk_14, game->m_unk_1C, game->m_unk_18, game->m_unk_24, game->m_unk_28);

    int xp = XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardXP();
    char playerInfo[20] = {0};
    XP_API_MEMSET(playerInfo, 0, sizeof(playerInfo));
    sprintf(playerInfo, "%d|%d|%d", 0, 0, xp);

    XPlayerManager::GetInstance()->m_unk_4->m__ROOM_INFO->m_unk_C = 1;
    _ROOM_INFO *room = XPlayerManager::GetInstance()->m_unk_4->m__ROOM_INFO;
    room->m_unk_E = MpManager::GetInstance()->m_unk_18;
    XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_4, LOBBY_STATE_3);
    XPlayerManager::GetInstance()->m_unk_4->IsHandleEventCreatRoom(parameters, gameInfo, playerInfo);
    delete parameters;
    MpManager::GetInstance()->m_unk_4DA = true;
    FlashManager::GetInstance()->PushMenu("OnlineConnectToServer", false);
}
}

namespace Menus {
void OnlineGameMenu::GotFocus()
{
    MenuState::GotFocus();
    LocalizePage();
    for (int index = 0; index < m_unk_5C.size(); ++index) {
        FlashEventableObject *object = m_unk_5C[index];
        GetFlashEventManager()->Add(object);
    }
    GetFlashEventManager()->SetHandler(this);
    GLXPlayerLogin *login = static_cast<GLXPlayerLogin *>(XPlayerManager::GetInstance()->m_cglLive->m_unk_4);
    if (!login->m_unk_40)
        printf("assert %s failed(%d) %s\n",
               "GetXPlayerManager()->m_cGLLive->GetLoginPointer()->IsLoggedIn()", 76,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/Multiplayer/Online/OnlineGameMenu.cpp");
    m_unk_C1 = false;
    boost::intrusive_ptr<glitch::video::ITexture> avatar =
        XPlayerManager::GetInstance()->m_online->m_unk_4->getCurrentPlayerLeaderboardAvatar();
    if (avatar)
        FlashManager::GetInstance()->SubstituteTexture("avatar", avatar);
    if (Application::GetInstance()->m_unk_7C == 2)
        m_unk_C1 = true;
    CGameSettings::GetInstance()->m_unk_4 = false;
    CGameSettings::GetInstance()->m_unk_68 = 0;
}
}

namespace Menus {
void OnlineGameMenu::SetXpBar(int xp)
{
    if (xp > MAX_XP) {
        FlashManager::GetInstance()->GotoFrame("xp_fill", 99, false);
        return;
    }
    int levelXp;
    int nextLevelXp;
    MpManager::GetInstance()->MP_GetLevelCap(xp, levelXp, nextLevelXp);
    int percent = static_cast<float>(xp - levelXp) / static_cast<float>(nextLevelXp - levelXp) * 100.0f;
    if (percent >= 0 && percent <= 100)
        FlashManager::GetInstance()->GotoFrame("xp_fill", percent, false);
    else
        FlashManager::GetInstance()->GotoFrame("xp_fill", 0, false);
}
}

namespace Menus {
OnlineGameMenu::~OnlineGameMenu()
{
}
}

namespace Menus {
void OnlineGameMenu::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
std::string OnlineGameMenu::IntToString(int number)
{
    char text[50];
    sprintf(text, "%d", number);
    return text;
}
}

namespace Menus {
void OnlineGameMenu::LocalizePage()
{
    char text[1024];
    GXCharToChar(text, GetString(161), false);
    FlashManager::GetInstance()->SetText("txt_online_title", text, false);
    FlashManager::GetInstance()->SetVisible("txt_online_title", true, false);
    GXCharToChar(text, GetString(761), false);
    m_unk_C4[2].SetText(text, true);
    m_unk_C4[2].SetVisible(true);
    GXCharToChar(text, GetString(809), false);
    m_unk_C4[4].SetText(text, true);
    m_unk_C4[4].SetVisible(true);
    GXCharToChar(text, GetString(759), false);
    m_unk_C4[6].SetText(text, true);
    m_unk_C4[6].SetVisible(true);
    GXCharToChar(text, GetString(760), false);
    m_unk_C4[8].SetText(text, true);
    m_unk_C4[8].SetVisible(true);
    GXCharToChar(text, GetString(607), false);
    m_unk_C4[10].SetText(text, true);
    m_unk_C4[10].SetVisible(true);
    GXCharToChar(text, GetString(1275), false);
    m_unk_C4[13].SetText(text, true);
    m_unk_C4[13].SetVisible(true);
}
}

namespace Menus {
void OnlineGameMenu::SetRankIcon(int level)
{
    if (m_unk_D0.empty())
        return;
    int icon = 0;
    if (level < 0 || level > MAX_RANKED_LEVEL)
        icon = 0;
    else if (level <= 3)
        icon = 0;
    else if (level >= 4 && level <= 6)
        icon = 1;
    else if (level >= 7 && level <= 9)
        icon = 2;
    else if (level >= 10 && level <= 14)
        icon = 3;
    else if (level >= 15 && level <= 19)
        icon = 4;
    else if (level >= 20 && level <= 24)
        icon = 5;
    else if (level >= 25 && level <= 29)
        icon = 6;
    else if (level >= 30 && level <= 34)
        icon = 7;
    else if (level >= 35 && level <= 39)
        icon = 8;
    else if (level >= 40 && level <= 44)
        icon = 9;
    else if (level >= 45 && level <= 49)
        icon = 10;
    else if (level >= 50 && level <= 54)
        icon = 11;
    else if (level >= 55 && level <= 61)
        icon = 12;
    else if (level >= 62 && level <= 67)
        icon = 13;
    else if (level >= 68 && level <= 72)
        icon = 14;
    m_unk_D0[icon].SetVisible(true);
}
}

namespace Menus {
void OnlineGameMenu::HideAllRankIcons()
{
    if (m_unk_D0.empty())
        return;
    for (int i = 0; i < m_unk_D0.size(); ++i)
        m_unk_D0[i].SetVisible(false);
}
}

namespace Menus {
bool OnlineGameMenu::Notify(const MenuWidget *, int)
{
    return true;
}
}
