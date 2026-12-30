#include "Menus/OnlineLoggingInScrn.h"
#include "game/Application.h"
#include "game/CGLLive.h"
#include "game/CLobbySkin.h"
#include "game/COnline.h"
#include "game/FlashManager.h"
#include "game/VoxSoundManager.h"
#include "game/XPlayerManager.h"
#include "glitch/core/vector3d.h"

extern void fn_00443bc4(int, char *, ...);

static XPlayerManager *GetXPlayerManager()
{
    if (!XPlayerManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 201,
               "../../src/IO/Network/XPlayerManager/XPlayerManager.h");
    return XPlayerManager::Singleton;
}

static VoxSoundManager *GetVoxSoundManager()
{
    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "../../src/IO/Audio/VoxSoundManager.h");
    return VoxSoundManager::Singleton;
}

namespace Menus {

void OnlineLoggingInScrn::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2)
        m_eventInfo = event;
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2 || event.m_unk_20 != 0x104)
        return;

    Application::GetInstance()->m_unk_7C = 0;

    if (GetXPlayerManager()->IsAvailable()) {
        CGLLive *live = GetXPlayerManager()->m_cglLive;
        if (live)
            live->IsHandleEventBack(true);
    }

    COnline *online = GetXPlayerManager()->m_online;
    if (online) {
        delete online;
        GetXPlayerManager()->m_online = NULL;
    }

    CLobbySkin *lobbySkin = GetXPlayerManager()->m_unk_4;
    if (lobbySkin) {
        delete lobbySkin;
        GetXPlayerManager()->m_unk_4 = NULL;
    }

    glitch::core::vector3df soundPos(0.0f, 0.0f, 0.0f);
    GetVoxSoundManager()->Play("sfx_menu_back", soundPos, 0, false);
    FlashManager::GetInstance()->PopMenu(false);
    fn_00443bc4(8, "FlashButton::BACK");
}

}
