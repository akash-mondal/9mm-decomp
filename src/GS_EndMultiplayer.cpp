#include "game/GS_EndMultiplayer.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/GlobalEventManager.h"
#include "game/IEvent.h"
#include "glitch/IDevice.h"
#include "glitch/core/rect.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/SColor.h"
#include <stdio.h>

extern int g_ScreenW;
extern int g_ScreenH;
extern glitch::IDevice **g_00514658;
extern int *g_005146a8;
extern int *g_005146c8;

__attribute__((optnone)) GS_EndMultiplayer::GS_EndMultiplayer()
    : m_timer(3000)
{
    m_unk_18.c[0] = 0;
    m_unk_18.c[1] = 0;
    m_unk_18.c[2] = 0;
    m_unk_18.c[3] = 0;

    m_unk_14.c[0] = 0;
    m_unk_14.c[1] = 0;
    m_unk_14.c[2] = 0;
    m_unk_14.c[3] = 255;
}

GS_EndMultiplayer::~GS_EndMultiplayer()
{
}

bool GS_EndMultiplayer::isKindOf(int kind)
{
    return kind == 12;
}

int GS_EndMultiplayer::GetTimer()
{
    return m_timer;
}

__attribute__((optnone, noinline)) void GS_EndMultiplayer::onEvent(const IEvent *, const EventManager *)
{
}

void GS_EndMultiplayer::Render()
{
    if (GetParent(0)) {
        GetParent(0)->Render();
    }

    glitch::video::CNullDriver *driver = (*g_00514658)->m_nullDriver;
    driver->beginScene2D();

    glitch::core::recti rect;
    rect.m_unk_0 = 0;
    rect.m_unk_4 = 0;
    rect.m_unk_8 = *g_005146c8;
    rect.m_unk_C = *g_005146a8;

    glitch::video::SColor color = m_unk_18.getInterpolated(
        m_unk_14, static_cast<float>(m_timer) / 3000.0f);
    Application::GetInstance()->DrawRectangle(color, rect);

    driver->endScene2D();
}

void GS_EndMultiplayer::Release()
{
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
            "../../src/GameSettings.h");
    }
    CGameSettings::Singleton->m_unk_E = false;

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 107,
            "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(EVENT_TOUCH_MOVE, this);

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 107,
            "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(EVENT_TOUCH_PRESS, this);
}
