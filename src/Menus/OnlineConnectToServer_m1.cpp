#include "Menus/OnlineConnectToServer.h"
#include "game/CLobbySkin.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "glitch/core/vector3d.h"

extern void fn_00443bc4(int, char *, ...);

namespace Menus {

void OnlineConnectToServer::HandleEvent(const SEventInfo &event)
{
    if (m_eventInfo.m_unk_4 == 0 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2 || event.m_unk_20 != 0x104) {
        return;
    }

    glitch::core::vector3df soundPos = {0.0f, 0.0f, 0.0f};
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_menu_back", soundPos, 0, false);

    if (!XPlayerManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }
    XPlayerManager::Singleton->m_unk_4->SetOnlineState(LOBBY_STATE_18, LOBBY_STATE_3);

    if (!XPlayerManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    }
    XPlayerManager::Singleton->m_unk_4->IsHandleEventLeaveRoom();

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->m_unk_4D9 = false;

    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    MpManager::Singleton->MP_EndCommunication();

    FlashManager::GetInstance()->PopMenu(false);
    fn_00443bc4(8, "FlashButton::BACK");
}

}
