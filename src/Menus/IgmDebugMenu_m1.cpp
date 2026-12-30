#include "Menus/IgmDebugMenu.h"
#include "game/CLevel.h"
#include "game/CZonesManager.h"
#include "game/FlashButton.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/FlashSwitchButton.h"
#include "game/FlashSwitchButtonCopSt.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

extern void fn_00443bc4(int, char *, ...);
extern FlashEventManager *fn_0005468d();

template <typename T>
static __attribute__((always_inline)) inline void PushBack(std::vector<T> &vector, const T &value)
{
    void (std::vector<T>::* volatile pushBack)(const T &) = &std::vector<T>::push_back;
    (vector.*pushBack)(value);
}

namespace Menus {

void IgmDebugMenu::GotFocus()
{
    FlashManager *manager = FlashManager::GetInstance();
    MenuState::GotFocus();

    manager->SetVisible("widgetIGM", true, false);
    manager->SetVisible("mc_objectivesbg", true, false);
    manager->SetVisible("btn_restart", false, false);
    FlashManager::GetInstance()->SetVisible("btn_maimmenu_igm", false, false);
    manager->SetVisible("btn_armory", false, false);
    manager->SetVisible("btn_score", false, false);
    manager->SetVisible("btn_objective", false, false);
    manager->SetVisible("btn_shop", false, false);

    for (unsigned int i = 0; i < m_unk_5C.size(); ++i) {
        FlashEventableObject *object = m_unk_5C[i];
        if (object->m_unk_C == 0xB) {
            static_cast<FlashSwitchButtonCopSt *>(object)->PrepSwitcher();
        }
    }

    fn_0005468d()->SetHandler(this);
}

IgmDebugMenu::IgmDebugMenu()
    : MenuState("IgmDebugMenu")
{
    PushBack(m_unk_90, 5);

    PushBack<FlashEventableObject *>(m_unk_5C, new FlashSwitchButtonCopSt(
        false, 0x57, "mc_fps_switchon", "mc_fps_switchoff", "fps_switch_bg", "txt_fps",
        0x3E, 0x3F, false));
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashSwitchButtonCopSt(
        false, 0x58, "mc_navmesh_switchon", "mc_navmesh_switchoff", "navmesh_switch_bg", "txt_navmesh",
        0x3C, 0x3D, false));

    bool collisionDebug = CLevel::s_bDebugCol;
    PushBack<FlashEventableObject *>(m_unk_5C, new FlashSwitchButtonCopSt(
        collisionDebug, 0x59, "mc_collision_switchon", "mc_collision_switchoff", "collision_switch_bg", "txt_collision",
        0x40, 0x41, false));

    PushBack<FlashEventableObject *>(m_unk_5C, new FlashButton("btn_igmback", 0x14, "txt_back", 0x2FC, false, false));
}

void IgmDebugMenu::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C != 2) {
        return;
    }

    switch (event.m_unk_20) {
    case 0x14: {
        fn_00443bc4(8, "IGM_BACK");
        FlashManager::GetInstance()->PopMenu(false);

        glitch::core::vector3df soundPos = { 0.0f, 0.0f, 0.0f };
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play("sfx_dealer_int_wrong_answer", soundPos, 0, false);
        return;
    }
    case 0x57: {
        FlashSwitchButtonCopSt *button =
            static_cast<FlashSwitchButtonCopSt *>(fn_0005468d()->GetObject(0x57));
        if (button->IsOn()) {
            fn_00443bc4(8, "IGM_FPS_DEBUG_OFF");
            CLevel::s_bDebugInfo = false;
            button->SetSwitcherText(false);
        } else {
            fn_00443bc4(8, "IGM_FPS_DEBUG_ON");
            CLevel::s_bDebugInfo = true;
            button->SetSwitcherText(true);
        }
        return;
    }
    case 0x58: {
        FlashSwitchButtonCopSt *button =
            static_cast<FlashSwitchButtonCopSt *>(fn_0005468d()->GetObject(0x58));
        if (button->IsOn()) {
            fn_00443bc4(8, "IGM_NAVMESH_DEBUG_OFF");
            CLevel::s_bDebugNavMesh = false;
            if (!CZonesManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 86,
                       "../../src/Gameplay/Core/Zones/ZonesManager.h");
            }
            CZonesManager::Singleton->UpdateNavMeshVisibility();
            button->SetSwitcherText(false);
        } else {
            fn_00443bc4(8, "IGM_NAVMESH_DEBUG_ON");
            if (!CZonesManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 86,
                       "../../src/Gameplay/Core/Zones/ZonesManager.h");
            }
            CZonesManager::Singleton->UpdateNavMeshVisibility();
            button->SetSwitcherText(true);
        }
        return;
    }
    case 0x59: {
        FlashSwitchButtonCopSt *button =
            static_cast<FlashSwitchButtonCopSt *>(fn_0005468d()->GetObject(0x59));
        if (button->IsOn()) {
            fn_00443bc4(8, "IGM_COLLISION_DEBUG_OFF");
            CLevel::s_bDebugCol = false;
            button->SetSwitcherText(false);
        } else {
            fn_00443bc4(8, "IGM_COLLISION_DEBUG_ON");
            button->SetSwitcherText(true);
        }
        return;
    }
    default:
        return;
    }
}

}
