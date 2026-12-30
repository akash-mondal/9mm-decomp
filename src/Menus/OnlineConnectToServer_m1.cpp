#include "Menus/OnlineConnectToServer.h"
#include "game/CLobbySkin.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "glitch/core/vector3d.h"

void FLASH_DBG(int, char *, ...);

namespace Menus {

int OnlineConnectToServer::HandleEvent(const SEventInfo &event)
{
    int previousState = m_eventInfo.m_unk_4;
    if (previousState == 0 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2 || event.m_unk_20 != 0x104) {
        if (previousState != 0) {
            return previousState;
        }
        return event.m_unk_C == 2 ? event.m_unk_24 : 0;
    }

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (VoxSoundManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_menu_back", soundPos, 0, false);

    if (XPlayerManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }
    CLobbySkin *lobbySkin = XPlayerManager::Singleton->m_unk_4;
    lobbySkin->SetOnlineState(LOBBY_STATE_18, LOBBY_STATE_3);

    if (XPlayerManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }
    lobbySkin = XPlayerManager::Singleton->m_unk_4;
    lobbySkin->IsHandleEventLeaveRoom();

    if (MpManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->m_unk_4D9 = false;

    if (MpManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->MP_EndCommunication();

    FlashManager::GetInstance()->PopMenu(false);
    FLASH_DBG(8, "FlashButton::BACK");
}

}
