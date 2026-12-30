#include "Menus/CustomizeGamepad.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/SEventInfo.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <cstdio>

extern void GXCharToChar(char *dst, const char *src, bool flag);

namespace Menus {

void CustomizeGamepad::EnterListenerMode()
{
    if (m_unk_F4 == -1) {
        return;
    }

    if (!GlobalEventManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                    "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(4, static_cast<IEventRecv *>(this));

    if (!GlobalEventManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                    "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(0, static_cast<IEventRecv *>(this));

    for (int i = 0; i < static_cast<int>(m_unk_5C.size()); ++i) {
        if (m_unk_F4 != i) {
            m_unk_5C[i]->SetState(1);
        }
    }

    m_unk_134 = true;
    FlashManager::GetInstance()->m_unk_284 = true;

    if (m_unk_F8[m_unk_F4] != -1) {
        m_unk_E4[m_unk_F8[m_unk_F4]]->SetPosition(-1000, -1000);
    }
    static_cast<FlashButton *>(m_unk_5C[m_unk_F4])->m_unk_14.GotoFrame("waiting", true);

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char hint[512];
    GXCharToChar(hint, strings->m_unk_0 + strings->m_unk_4[0x15e0 / 4], false);
    FlashManager::GetInstance()->SetText("txt_cg_hint", hint, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_hint", true, false);
}

void CustomizeGamepad::ExitListenerMode()
{
    if (m_unk_F4 == -1) {
        return;
    }

    if (!GlobalEventManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                    "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(4, static_cast<IEventRecv *>(this));

    if (!GlobalEventManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                    "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(0, static_cast<IEventRecv *>(this));

    for (int i = 0; i < static_cast<int>(m_unk_5C.size()); ++i) {
        if (m_unk_F4 != i) {
            m_unk_5C[i]->SetState(0);
        }
    }

    static_cast<FlashButton *>(m_unk_5C[m_unk_F4])->m_unk_14.GotoFrame("pressed", true);
    FlashManager::GetInstance()->m_unk_284 = false;
    m_unk_134 = false;
    m_unk_F4 = -1;

    glitch::core::vector3df zero(0.0f, 0.0f, 0.0f);
    if (!VoxSoundManager::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                    "../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play("sfx_tap_continue", zero, 0, false);

    CStrings *strings = Application::GetInstance()->m_unk_44;
    char hint[512];
    GXCharToChar(hint, strings->m_unk_0 + strings->m_unk_4[0x158c / 4], false);
    FlashManager::GetInstance()->SetText("txt_cg_hint", hint, false, true);
    FlashManager::GetInstance()->SetVisible("txt_cg_hint", true, false);
}

}
