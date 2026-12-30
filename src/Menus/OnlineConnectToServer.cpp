#include "glitch/ps/PSConstants.h"

#include "Menus/OnlineConnectToServer.h"

#include "Menus/MainMenuConfirm.h"

#include "game/Application.h"

#include "game/CLobbyParameterAndQuery.h"

#include "game/CLobbySkin.h"

#include "game/COnline.h"

#include "game/CStrings.h"

#include "game/Comms.h"

#include "game/FlashButton.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/GS_Loading.h"

#include "game/GamePacket.h"

#include "game/MpManager.h"

#include "game/VoxSoundManager.h"

#include "game/XPlayerLeaderBoard.h"

#include "game/XPlayerManager.h"

#include "game/_ROOM_INFO.h"

#include "game/gxStateStack.h"

#include "glitch/core/vector3d.h"

#include <cstdio>

#include <cstring>

void FLASH_DBG(int, char *, ...);

void GXCharToChar(char *, const char *, bool);

int S_GetTime();

int random(int);

extern "C" void XP_API_MEMSET(void *, int, unsigned int);

struct SLevelInfoMP
{
    const char *m_mapPath;
};

const SLevelInfoMP *GetLevelInfoMP(int);

struct CLobbyRoomEntry
{
    int m_unk_0;
    int m_unk_4;
    char m_state;
};

enum
{
    LEVEL_COUNT = 4,

    EVENT_CLICK = 2,
    BUTTON_BACK = 260,

    MESSAGE_SERVER_FULL = 2,
    MESSAGE_QUIT = 9,
    MESSAGE_GAME_INFO = 14,
    MESSAGE_PLAYER_INFO = 15,

    ERROR_ROOM_FULL = 0x400e,
    ERROR_ROOM_CLOSED = 0x400f,

    PLAYER_READY = 2,
    PLAYER_LAUNCHED = 3,

    ROLE_HOST = 1,
    ROLE_GUEST = 2,

    STATE_JOIN = 1,
    STATE_SET_READY = 2,
    STATE_WAIT_FOR_PLAYERS = 3,
    STATE_WAIT_FOR_LAUNCH = 4,
    STATE_CONNECT = 5,
    STATE_WAIT_FOR_GAME = 6,
    STATE_LOAD = 7,
    STATE_FAILED = 8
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
bool OnlineConnectToServer::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void OnlineConnectToServer::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}
}

namespace Menus {
void OnlineConnectToServer::GotFocus()
{
    MenuState::GotFocus();
    FlashManager::GetInstance()->SetVisible("txt_ConnectingToServer", false, false);
    GetFlashEventManager()->SetHandler(this);

    m_unk_C4 = STATE_JOIN;
    m_unk_CC = false;
    m_unk_CD = false;
    XPlayerManager::GetInstance()->m_unk_4->m_unk_4 = false;
    m_unk_C8 = S_GetTime();
}
}

namespace Menus {
OnlineConnectToServer::~OnlineConnectToServer()
{
}
}

namespace Menus {
OnlineConnectToServer::OnlineConnectToServer()
    : MenuState("OnlineConnectToServer")
{
    m_unk_C4 = 0;
    m_unk_C8 = 0;
    m_unk_CC = false;
    m_unk_CD = false;

    m_unk_90.push_back(23);
    m_unk_5C.push_back(new FlashButton("btn_back", BUTTON_BACK, "txt_back", 84, false, false));
}
}

namespace Menus {
void OnlineConnectToServer::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == EVENT_CLICK)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != EVENT_CLICK)
        return;

    switch (event.m_unk_20)
    {
    case BUTTON_BACK:
        VoxSoundManager::GetInstance()->Play("sfx_menu_back", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
        XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_18, LOBBY_STATE_3);
        XPlayerManager::GetInstance()->m_unk_4->IsHandleEventLeaveRoom();
        MpManager::GetInstance()->m_unk_4D9 = false;
        MpManager::GetInstance()->MP_EndCommunication();
        FlashManager::GetInstance()->PopMenu(false);
        FLASH_DBG(8, "FlashButton::BACK");
        break;
    }
}
}

namespace Menus {
void OnlineConnectToServer::HandleIncomingMessages()
{
    unsigned int size;
    unsigned char device;
    unsigned char *data;
    while ((data = reinterpret_cast<unsigned char *>(MpManager::GetInstance()->GetComms()->RecvData(size, device))) != NULL)
    {
        GamePacket *packet = new GamePacket(data, size);
        unsigned char message = packet->getByte();
        switch (message)
        {
        case MESSAGE_GAME_INFO:
            MpManager::GetInstance()->m_unk_4 = packet->getByte();
            MpManager::GetInstance()->m_unk_8 = packet->getByte();
            MpManager::GetInstance()->m_unk_C = packet->getByte();
            MpManager::GetInstance()->m_unk_18 = packet->getByte();
            MpManager::GetInstance()->m_unk_10 = packet->getByte();
            MpManager::GetInstance()->m_unk_14 = packet->getByte();
            MpManager::GetInstance()->m_unk_1C = packet->getByte();
            MpManager::GetInstance()->m_unk_24 = packet->getByte();
            MpManager::GetInstance()->m_unk_28 = packet->getByte();
            MpManager::GetInstance()->GetComms()->CommsLog(1, "JoinGameMenu::HandleincomingMessage() game info received!\n");
            m_unk_CC = true;
            break;
        case MESSAGE_PLAYER_INFO:
            for (int i = 0; i < 12; ++i)
            {
                MpManager::GetInstance()->m_playerInfos[i].m_unk_0 = packet->getByte();
                MpManager::GetInstance()->m_playerInfos[i].m_unk_15 = packet->getByte();
                MpManager::GetInstance()->m_playerInfos[i].m_unk_17 = packet->getByte();
                MpManager::GetInstance()->m_playerInfos[i].m_unk_18 = 0;
                MpManager::GetInstance()->m_playerInfos[i].m_unk_19 = 0;
                packet->getBytes(MpManager::GetInstance()->m_playerInfos[i].m_name, 20);
            }
            MpManager::GetInstance()->GetComms()->CommsLog(1, "JoinGameMenu::HandleincomingMessage() player info received!\n");
            m_unk_CD = true;
            break;
        case MESSAGE_QUIT:
            MpManager::GetInstance()->m_unk_4D9 = false;
            XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_18, LOBBY_STATE_3);
            XPlayerManager::GetInstance()->m_unk_4->IsHandleEventLeaveRoom();
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(21);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            break;
        case MESSAGE_SERVER_FULL:
            MpManager::GetInstance()->m_unk_4D9 = false;
            XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_18, LOBBY_STATE_3);
            XPlayerManager::GetInstance()->m_unk_4->IsHandleEventLeaveRoom();
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(22);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            break;
        }
    }
}
}

namespace Menus {
void OnlineConnectToServer::UpdateInternalState()
{
    switch (m_unk_C4)
    {
    case STATE_JOIN:
        switch (XPlayerManager::GetInstance()->m_unk_4->m_unk_148)
        {
        case ERROR_ROOM_FULL:
            XPlayerManager::GetInstance()->m_unk_4->IsHandleEventBack(false);
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(22);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            break;
        case ERROR_ROOM_CLOSED:
            XPlayerManager::GetInstance()->m_unk_4->IsHandleEventBack(false);
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(21);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            break;
        }
        if (XPlayerManager::GetInstance()->m_unk_4->GetOnlineState() == LOBBY_STATE_13
            || (XPlayerManager::GetInstance()->m_unk_4->GetOnlineState() == LOBBY_STATE_14 && XPlayerManager::GetInstance()->m_unk_4->m_unk_14 == 2))
            m_unk_C4 = STATE_SET_READY;
        break;
    case STATE_SET_READY:
    {
        char text[1024];
        if (XPlayerManager::GetInstance()->m_unk_4->m_unk_168 && XPlayerManager::GetInstance()->m_unk_4->m_unk_168->m_state == PLAYER_READY)
        {
            XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_16, LOBBY_STATE_13);
            XPlayerManager::GetInstance()->m_unk_4->IsHandleEventSetReady();
            if (XPlayerManager::GetInstance()->m_unk_4->m_unk_190 == ROLE_HOST)
            {
                m_unk_C4 = STATE_WAIT_FOR_PLAYERS;
                GXCharToChar(text, GetString(1262), false);
                FlashManager::GetInstance()->SetText("txt_ConnectingToServer", text, false);
                FlashManager::GetInstance()->SetVisible("txt_ConnectingToServer", true, false);
            }
            else if (XPlayerManager::GetInstance()->m_unk_4->m_unk_190 == ROLE_GUEST)
            {
                m_unk_C4 = STATE_WAIT_FOR_LAUNCH;
                GXCharToChar(text, GetString(157), false);
                FlashManager::GetInstance()->SetText("txt_ConnectingToServer", text, false);
                FlashManager::GetInstance()->SetVisible("txt_ConnectingToServer", true, false);
            }
            else
            {
                printf("assert %s failed(%d) %s\n", "0", 217,
                       "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/Multiplayer/Online/OnlineConnectToServer.cpp");
            }
        }
        else if (XPlayerManager::GetInstance()->m_unk_4->m_unk_190 == ROLE_GUEST)
        {
            m_unk_C4 = STATE_WAIT_FOR_LAUNCH;
            GXCharToChar(text, GetString(157), false);
            FlashManager::GetInstance()->SetText("txt_ConnectingToServer", text, false);
            FlashManager::GetInstance()->SetVisible("txt_ConnectingToServer", true, false);
        }
        else if (XPlayerManager::GetInstance()->m_unk_4->m_unk_190 == ROLE_HOST)
        {
            m_unk_C4 = STATE_WAIT_FOR_PLAYERS;
            GXCharToChar(text, GetString(1262), false);
            FlashManager::GetInstance()->SetText("txt_ConnectingToServer", text, false);
            FlashManager::GetInstance()->SetVisible("txt_ConnectingToServer", true, false);
        }
        else
        {
            printf("assert %s failed(%d) %s\n", "0", 241,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/Multiplayer/Online/OnlineConnectToServer.cpp");
        }
        break;
    }
    case STATE_WAIT_FOR_PLAYERS:
    {
        bool allLaunched = true;
        for (int i = 0; i < XPlayerManager::GetInstance()->m_unk_4->m_unk_16C; ++i)
        {
            if (XPlayerManager::GetInstance()->m_unk_4->m_unk_164[i]->m_state != PLAYER_LAUNCHED)
                allLaunched = false;
        }
        if (allLaunched)
        {
            XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_19, LOBBY_STATE_13);
            XPlayerManager::GetInstance()->m_unk_4->IshandleEventLaunch();
            m_unk_C4 = STATE_WAIT_FOR_LAUNCH;
        }
        break;
    }
    case STATE_WAIT_FOR_LAUNCH:
        if (XPlayerManager::GetInstance()->m_unk_4->GetOnlineState() == LOBBY_STATE_20)
        {
            MpManager::GetInstance()->m_unk_4D9 = false;
            m_unk_C4 = STATE_CONNECT;
            MpManager::GetInstance()->MP_ResetGameDetails();
            MpManager::GetInstance()->MP_StartClient(false);
        }
        else if (XPlayerManager::GetInstance()->m_unk_4->m_unk_190 == ROLE_HOST && XPlayerManager::GetInstance()->m_unk_4->GetOnlineState() != LOBBY_STATE_19)
        {
            sscanf(XPlayerManager::GetInstance()->m_unk_4->m__ROOM_INFO->m_unk_20, "%d|%d|%d|%d|%d|%d|%d|%d",
                   &MpManager::GetInstance()->m_unk_C, &MpManager::GetInstance()->m_unk_8, &MpManager::GetInstance()->m_unk_10, &MpManager::GetInstance()->m_unk_14,
                   &MpManager::GetInstance()->m_unk_1C, &MpManager::GetInstance()->m_unk_18, &MpManager::GetInstance()->m_unk_24, &MpManager::GetInstance()->m_unk_28);

            int lastLevel = MpManager::GetInstance()->m_unk_8;
            while (MpManager::GetInstance()->m_unk_8 == lastLevel)
                MpManager::GetInstance()->m_unk_8 = random(LEVEL_COUNT);

            CLobbyParameterAndQuery *query = new CLobbyParameterAndQuery();
            char gameType[20] = {0};
            sprintf(gameType, "%d", MpManager::GetInstance()->m_unk_C);
            query->SetParameterValue(0, gameType);
            char level[20] = {0};
            sprintf(level, "%d", MpManager::GetInstance()->m_unk_8);
            query->SetParameterValue(1, level);
            char param2[20] = {0};
            sprintf(param2, "%d", MpManager::GetInstance()->m_unk_10);
            query->SetParameterValue(2, param2);
            char param3[20] = {0};
            sprintf(param3, "%d", MpManager::GetInstance()->m_unk_14);
            query->SetParameterValue(3, param3);
            char param4[20] = {0};
            sprintf(param4, "%d", MpManager::GetInstance()->m_unk_1C);
            query->SetParameterValue(4, param4);
            char maxPlayers[20] = {0};
            sprintf(maxPlayers, "%d", MpManager::GetInstance()->m_unk_18);
            query->SetParameterValue(5, maxPlayers);

            char roomInfo[30] = {0};
            sprintf(roomInfo, "%d|%d|%d|%d|%d|%d|%d|%d",
                    MpManager::GetInstance()->m_unk_C, MpManager::GetInstance()->m_unk_8, MpManager::GetInstance()->m_unk_10, MpManager::GetInstance()->m_unk_14,
                    MpManager::GetInstance()->m_unk_1C, MpManager::GetInstance()->m_unk_18, MpManager::GetInstance()->m_unk_24, MpManager::GetInstance()->m_unk_28);

            int xp = static_cast<XPlayerLeaderBoard *>(XPlayerManager::GetInstance()->m_online->m_unk_4)->getCurrentPlayerLeaderboardXP();
            char playerInfo[20] = {0};
            XP_API_MEMSET(playerInfo, 0, sizeof(playerInfo));
            sprintf(playerInfo, "%d|%d|%d", 0, 0, xp);

            XPlayerManager::GetInstance()->m_unk_4->m__ROOM_INFO->m_unk_C = true;
            XPlayerManager::GetInstance()->m_unk_4->m__ROOM_INFO->m_unk_E = MpManager::GetInstance()->m_unk_18;
            XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_14, LOBBY_STATE_3);
            XPlayerManager::GetInstance()->m_unk_4->IsHandleEventSetGameParam(roomInfo, query);
            delete query;
            m_unk_C4 = STATE_JOIN;
        }
        break;
    case STATE_CONNECT:
        if (MpManager::GetInstance()->GetComms() && MpManager::GetInstance()->GetComms()->GetDevicesNo() > 0)
        {
            int device = MpManager::GetInstance()->GetComms()->GetDeviceIdxFromMenu(0);
            if (device != -1)
            {
                if (!MpManager::GetInstance()->GetComms()->m_unk_5C[device])
                    printf("assert %s failed(%d) %s\n", "dd", 354,
                           "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/Multiplayer/Online/OnlineConnectToServer.cpp");
                if (MpManager::GetInstance()->GetComms()->ConnectToServer_LocalWiFi(device))
                    m_unk_C4 = STATE_WAIT_FOR_GAME;
                else
                    m_unk_C4 = STATE_FAILED;
            }
            else
            {
                m_unk_C4 = STATE_FAILED;
            }
        }
        break;
    case STATE_WAIT_FOR_GAME:
        if (m_unk_CC && m_unk_CD)
            m_unk_C4 = STATE_LOAD;
        else if (!MpManager::GetInstance()->GetComms() || !MpManager::GetInstance()->GetComms()->m_unk_4 || !MpManager::GetInstance()->GetComms()->IsConnected())
            m_unk_C4 = STATE_FAILED;
        else
            HandleIncomingMessages();
        break;
    case STATE_LOAD:
    {
        MpManager::GetInstance()->GetComms()->m_unk_4 = 3;
        GS_Loading *loading = new GS_Loading();
        loading->m_unk_18 = GetLevelInfoMP(MpManager::GetInstance()->m_unk_8)->m_mapPath;
        Application::GetInstance()->m_gxStateStack.ClearStateStack();
        Application::GetInstance()->m_gxStateStack.PushState(loading);
        break;
    }
    case STATE_FAILED:
        MpManager::GetInstance()->m_unk_4D9 = false;
        XPlayerManager::GetInstance()->m_unk_4->SetOnlineState(LOBBY_STATE_18, LOBBY_STATE_3);
        XPlayerManager::GetInstance()->m_unk_4->IsHandleEventLeaveRoom();
        FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(20);
        FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
        break;
    }
}
}

namespace Menus {
void OnlineConnectToServer::Update()
{
    if (!UpdateLobbyConnectionStatus())
        UpdateInternalState();
}
}
