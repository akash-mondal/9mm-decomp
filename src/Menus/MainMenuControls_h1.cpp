// Menus/MainMenuControls_h1.cpp
#include "Menus/MainMenuControls.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/FlashButton.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/FlashSwitchButtonCopSt.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

namespace Menus {

void MainMenuControls::HandleEvent(const SEventInfo &event)
{
    if (!m_eventInfo.m_unk_4 && event.m_unk_C == 2) {
        m_eventInfo = event;
    }
    m_eventInfo.m_unk_4 = 0;

    if (event.m_unk_C == 0) {
        if (event.m_unk_20 != 0x154) {
            return;
        }
        SetSensitivity(event.m_unk_18, event.m_unk_1C);
        m_unk_C4->SetEnable(false);
        m_unk_B8 = true;
        m_unk_C8->SetEnable(false);
        m_unk_CC->SetEnable(false);
        m_unk_D0->SetEnable(false);
        m_unk_DC->SetEnable(false);
        m_unk_D8->SetEnable(false);
        m_unk_D4->SetEnable(false);
        m_unk_E4->SetEnable(false);
        m_unk_C1 = true;
        return;
    }

    if (event.m_unk_C != 2) {
        return;
    }

    if (m_unk_C1) {
        if (event.m_unk_20 == 0x154) {
            glitch::core::vector3df soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
            SetSensitivity(event.m_unk_18, event.m_unk_1C);
        }
        m_unk_B8 = false;
        m_unk_BC = -1;
        m_unk_E4->SetEnable(true);
        m_unk_C4->SetEnable(true);
        m_unk_C8->SetEnable(true);
        m_unk_CC->SetEnable(true);
        m_unk_D0->SetEnable(true);
        m_unk_DC->SetEnable(true);
        m_unk_D8->SetEnable(true);
        m_unk_D4->SetEnable(true);
        m_unk_C1 = false;
        return;
    }

    char *toggleText;
    switch (event.m_unk_20) {
    case 0x130: {
        glitch::core::vector3df soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        bool on = m_unk_C4->IsOn();
        if (!CGameSettings::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
        CGameSettings::Singleton->m_unk_51 = !on;
        m_unk_C4->SetSwitcherText(!on);
        return;
    }
    case 0x163: {
        glitch::core::vector3df soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        bool on = m_unk_C8->IsOn();
        if (!CGameSettings::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
        CGameSettings::Singleton->m_unk_1F = !on;
        m_unk_C8->SetSwitcherText(!on);
        return;
    }
    case 0x131: {
        glitch::core::vector3df soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        bool on = m_unk_CC->IsOn();
        if (!CGameSettings::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
        CGameSettings::Singleton->m_unk_6C = !on;
        m_unk_CC->SetSwitcherText(!on);
        if (on) {
            toggleText = &m_unk_E8;
        } else {
            toggleText = &m_unk_2E8;
        }
        break;
    }
    case 0x132: {
        glitch::core::vector3df soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        bool on = m_unk_D0->IsOn();
        if (!CGameSettings::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
        CGameSettings::Singleton->m_unk_6D = !on;
        m_unk_D0->SetSwitcherText(!on);
        if (on) {
            toggleText = &m_unk_E8;
        } else {
            toggleText = &m_unk_2E8;
        }
        break;
    }
    case 0x133: {
        glitch::core::vector3df soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        bool on = m_unk_DC->IsOn();
        if (!CGameSettings::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");
        CGameSettings::Singleton->m_unk_75 = !on;
        m_unk_DC->SetSwitcherText(!on);
        return;
    }
    case 0x134:
        if (Application::GetInstance()->CanUseGamepad())
            FlashManager::GetInstance()->PushMenu("CustomizeGamepad", false);
        else
            FlashManager::GetInstance()->PushMenu("MainMenuCustomizeControls", false);
        {
            glitch::core::vector3df soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        }
        return;
    case 0x146:
        FlashManager::GetInstance()->PushMenu("DetectGamepad", false);
        {
            glitch::core::vector3df soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play("sfx_menu_confirm", soundPos, 0, false);
        }
        return;
    case 0x104: {
        glitch::core::vector3df soundPos = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!VoxSoundManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play("sfx_menu_back", soundPos, 0, false);
        FlashManager::GetInstance()->PopMenu(false);
        return;
    }
    default:
        return;
    }
    FlashManager::GetInstance()->SetText("txt_crouch_togglehold", toggleText, false);
}

}
