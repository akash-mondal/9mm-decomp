#include "glitch/ps/PSConstants.h"

#include "Menus/JoinGameMenuBT.h"

#include "Menus/MainMenuConfirm.h"

#include "game/Application.h"

#include "game/CGameSettings.h"

#include "game/CStrings.h"

#include "game/Comms.h"

#include "game/FlashEventManager.h"

#include "game/FlashManager.h"

#include "game/GS_Loading.h"

#include "game/GamePacket.h"

#include "game/MpManager.h"

#include "game/gxStateStack.h"

#include <cstdio>

void GXCharToChar(char *, const char *, bool);

struct SLevelInfoMP
{
    const char *m_mapPath;
    int m_unk_4;
    int m_nameId;
};

const SLevelInfoMP *GetLevelInfoMP(int);

enum
{
    MESSAGE_SERVER_FULL = 2,
    MESSAGE_QUIT = 9,
    MESSAGE_GAME_INFO = 14,
    MESSAGE_PLAYER_INFO = 15,

    STATE_START = 1,
    STATE_SEARCH = 2,
    STATE_WAIT_FOR_GAME = 3,
    STATE_LOAD = 4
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
bool JoinGameMenuBT::Notify(const MenuWidget *, int)
{
    return true;
}
}

namespace Menus {
void JoinGameMenuBT::HandleEvent(const SEventInfo &)
{
}
}

namespace Menus {
void JoinGameMenuBT::LostFocus()
{
    MenuState::LostFocus();
    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
    m_unk_C4 = 0;
}
}

namespace Menus {
JoinGameMenuBT::~JoinGameMenuBT()
{
}
}

namespace Menus {
JoinGameMenuBT::JoinGameMenuBT()
    : MenuState("JoinGameMenuBT")
{
    m_unk_C4 = 0;
    m_unk_C8 = false;
    m_unk_C9 = false;
    m_unk_90.push_back(28);
}
}

namespace Menus {
void JoinGameMenuBT::GotFocus()
{
    MenuState::GotFocus();
    FlashManager *flash = FlashManager::GetInstance();
    char text[1024];
    GXCharToChar(text, GetString(1043), false);
    flash->SetText("txt_loggingin", text, false);
    flash->SetVisible("txt_loggingin", true, false);
    GetFlashEventManager()->SetHandler(this);
    m_unk_C4 = STATE_START;
    CGameSettings::GetInstance()->m_unk_68 = 6;
    CGameSettings::GetInstance()->m_unk_4 = false;
}
}

namespace Menus {
void JoinGameMenuBT::HandleIncomingMessage()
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
            MpManager::GetInstance()->GetComms()->CommsLog(1, "JoinGameMenuBT::HandleincomingMessage() game info received!\n");
            m_unk_C8 = true;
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
            MpManager::GetInstance()->GetComms()->CommsLog(1, "JoinGameMenuBT::HandleincomingMessage() player info received!\n");
            m_unk_C9 = true;
            break;
        case MESSAGE_QUIT:
            MpManager::GetInstance()->GetComms()->CommsLog(1, "JoinGameMenuBT::HandleincomingMessage() Received QUIT from %d\n", device);
            MpManager::GetInstance()->GetComms()->RemoveDevice(device);
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(10);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            m_unk_C4 = 1;
            break;
        case MESSAGE_SERVER_FULL:
            MpManager::GetInstance()->GetComms()->CommsLog(1, "JoinGameMenuBT::HandleincomingMessage() Received SERVER FULL from %d\n", device);
            FlashManager::GetInstance()->PushMenu("MainMenuConfirm", false);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->SetConfirmActionType(9);
            FlashManager::GetInstance()->ConfirmForActionMainMenu()->ShowConfirmText();
            m_unk_C4 = 1;
            break;
        }
    }
}
}

namespace Menus {
void JoinGameMenuBT::UpdateInternalState()
{
    switch (m_unk_C4)
    {
    case STATE_START:
        m_unk_C8 = false;
        m_unk_C9 = false;
        MpManager::GetInstance()->MP_BeginCommunication();
        MpManager::GetInstance()->GetComms()->StartDiscoveryBT(false);
        m_unk_C4 = STATE_SEARCH;
        break;
    case STATE_SEARCH:
        if (MpManager::GetInstance()->GetComms()
            && (MpManager::GetInstance()->GetComms()->IsDiscoveryCanceled() || MpManager::GetInstance()->GetComms()->IsBTDeviceMismatch()))
        {
            MpManager::GetInstance()->GetComms()->CleanBT();
            MpManager::GetInstance()->MP_EndCommunication();
            FlashManager::GetInstance()->PopMenu(false);
        }
        if (MpManager::GetInstance()->GetComms() && MpManager::GetInstance()->GetComms()->IsBTDeviceConnected()
            && !MpManager::GetInstance()->GetComms()->IsBTDeviceMismatch())
        {
            MpManager::GetInstance()->MP_ResetGameDetails();
            MpManager::GetInstance()->MP_StartClientBT();
            MpManager::GetInstance()->GetComms()->SendDeviceDetails(false);
            m_unk_C4 = STATE_WAIT_FOR_GAME;
        }
        break;
    case STATE_WAIT_FOR_GAME:
        if (MpManager::GetInstance()->GetComms()->IsBluetoothDisconnected())
            m_unk_C4 = STATE_START;
        else if (m_unk_C8 && m_unk_C9)
            m_unk_C4 = STATE_LOAD;
        else
            HandleIncomingMessage();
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
    }
}
}

namespace Menus {
void JoinGameMenuBT::Update()
{
    MenuState::Update();
    UpdateInternalState();
}
}
