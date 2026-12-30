#include "game/CPlayerControl.h"
#include "game/Application.h"
#include "game/CBulletTime.h"
#include "game/CGameObjectManager.h"
#include "game/CLevel.h"
#include "game/EvStickMove.h"
#include "game/GlobalEventManager.h"
#include <cstdio>
#include <cstdlib>

extern unsigned int S_GetTime();
extern bool Is1024x768Res();

void CPlayerControl::ResetControls()
{
    m_unk_64 = 0.0f;
    m_unk_68 = 0.0f;
    m_unk_60 = 0.0f;
    m_unk_6C = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_4C = 0.0f;
    m_unk_50 = 0.0f;
    m_unk_70 = 0;
    m_unk_74 = 0;
    m_unk_78 = 0;
    m_unk_54 = 0.0f;
    m_unk_58 = 0.0f;
    m_unk_5C = 0.0f;
    m_unk_C = 0.0f;
    m_unk_10 = 0.0f;
    m_unk_14 = 0.0f;
    m_unk_18 = 0.0f;
    m_unk_38 = false;
    m_unk_44 = false;
    m_unk_45 = false;
    m_unk_29 = false;
    m_unk_2A = false;
    m_unk_2B = false;
    m_unk_2C = false;
    m_unk_2D = false;
    m_unk_F0 = false;
    m_unk_101 = false;
    m_unk_F1 = false;

    m_unk_80.m_value = 0.0f;
    m_unk_80.m_samples.clear();
    m_unk_AC.m_value = 0.0f;
    m_unk_AC.m_samples.clear();

    m_unk_D8.clear();
    m_unk_E0.clear();
    m_unk_E8.clear();

    m_unk_120 = 0;
    m_unk_128 = 0.0f;
    m_unk_124 = 0;
    m_unk_134 = 0.0f;
    m_unk_12C = 0;
    m_unk_130 = 0;
    m_unk_138 = 0;
    m_unk_148 = 0;
    m_unk_14C = 0;
}

void CPlayerControl::UpdateFromInput(int)
{
    if (m_unk_148 != 0 || m_unk_14C != 0) {
        float sensX1 = GetSensitivityX();
        int deltaX = static_cast<int>((static_cast<float>(m_unk_148) * sensX1 * static_cast<float>(Application::GetInstance()->m_unk_74)) / 1000.0f);
        float sensX2 = GetSensitivityX();
        int deltaY = static_cast<int>((static_cast<float>(m_unk_14C) * sensX2 * static_cast<float>(Application::GetInstance()->m_unk_74)) / 1000.0f);

        EvStickMove ev;
        ev.m_unk_4 = EVENT_PAD_STICK_MOVE;
        ev.m_x = static_cast<float>(deltaX);
        ev.m_y = static_cast<float>(deltaY);

        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->raiseSync(ev);
    }

    if (m_unk_120 != 0) {
        if (!CBulletTime::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
        }
        int timeDelta = CBulletTime::Singleton->GetTimeDelta();
        int step = (timeDelta > m_unk_120) ? m_unk_120 : timeDelta;
        m_unk_120 -= step;
        m_unk_58 = (static_cast<float>(step) * m_unk_128) / static_cast<float>(m_unk_124);
    } else {
        m_unk_58 = 0.0f;
    }

    if (m_unk_12C != 0) {
        if (!CBulletTime::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
        }
        int timeDelta = CBulletTime::Singleton->GetTimeDelta();
        int step = (timeDelta > m_unk_12C) ? m_unk_12C : timeDelta;
        m_unk_12C -= step;
        m_unk_6C = (static_cast<float>(step) * m_unk_134) / static_cast<float>(m_unk_130);
    } else {
        m_unk_6C = 0.0f;
    }

    if (m_unk_15C) {
        int absX = static_cast<int>(m_unk_C);
        if (absX < 0) absX = -absX;
        m_unk_154 += static_cast<float>(absX);
        int absY = static_cast<int>(m_unk_10);
        if (absY < 0) absY = -absY;
        m_unk_158 += static_cast<float>(absY);
    }

    float zero = 0.0f;
    unsigned int now1 = S_GetTime();
    m_unk_80.smooth(zero, now1, 0.2f, 600);
    unsigned int now2 = S_GetTime();
    m_unk_AC.smooth(zero, now2, 0.2f, 600);

    m_unk_C = m_unk_80.m_value;
    m_unk_10 = m_unk_AC.m_value;

    m_unk_D8.clear();
    m_unk_E0.clear();
    m_unk_E8.clear();
    m_unk_F0 = false;
    m_unk_101 = false;
}

void CPlayerControl::EnablePlayerRotate(bool enable)
{
    if (enable) {
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->attach(9, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->attach(10, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->attach(0xb, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->attach(0xc, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->attach(8, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->attach(0x10, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->attach(0x11, this);
    } else {
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->detach(9, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->detach(10, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->detach(0xb, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->detach(0xc, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->detach(8, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->detach(0x10, this);
        if (!GlobalEventManager::Singleton) {
            std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->detach(0x11, this);
    }
}
