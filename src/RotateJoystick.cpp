#include "game/EvAcceleration.h"
#include "functions.h"
#include "globals.h"
#include "game/RotateJoystick.h"
#include "glitch/core/position2d.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"

extern int *g_005146a8;
extern int *g_005146c8;

int EvAcceleration::GetSize() const
{
    return 0x20;
}

void RotateJoystick::SetPos(int, int)
{
}

RotateJoystick::RotateJoystick()
    : FlashEventableObject()
    , GyroscopeControl()
{
    m_unk_20 = 0;
    m_unk_24 = 0;
    m_unk_28 = 0;
    m_unk_2C = 0;
    m_unk_8 = 5;
    SetState(E_STATE_0);
    m_unk_20 = 0;
    m_unk_24 = 0;
    m_unk_28 = *g_005146c8;
    m_unk_2C = *g_005146a8;
    m_unk_C = 2;
}

bool RotateJoystick::IsPointIn(int x, int y) const
{
    return x >= m_unk_20 && y >= m_unk_24 && x <= m_unk_28 && y <= m_unk_2C;
}

void RotateJoystick::AttachMoveEvent(int first, int second, int third)
{
    SimpleEvent event;
    event.m_unk_0 = first;
    event.m_unk_4 = second;
    event.m_unk_8 = third;
    m_unk_30.push_back(event);
}

void RotateJoystick::DettachMoveEvent(int id)
{
    for (std::list<SimpleEvent>::iterator it = m_unk_30.begin(); it != m_unk_30.end();) {
        if (it->m_unk_0 == id)
            it = m_unk_30.erase(it);
        else
            ++it;
    }
}

void RotateJoystick::Move(int, int)
{
}

void RotateJoystick::Update()
{
}

RotateJoystick::~RotateJoystick()
{
}

void RotateJoystick::onEvent(float x, float y, float z, float gx, float gy, float gz)
{
    float diffX = m_unk_14 - x;
    if (diffX < 0.0f) {
        diffX = -diffX;
    }
    if (static_cast<double>(diffX) > 0.02) {
        m_unk_14 = x;
    }

    float diffY = m_unk_18 - y;
    if (diffY < 0.0f) {
        diffY = -diffY;
    }
    if (static_cast<double>(diffY) > 0.02) {
        m_unk_18 = y;
    }

    float diffZ = m_unk_1C - z;
    if (diffZ < 0.0f) {
        diffZ = -diffZ;
    }
    if (static_cast<double>(diffZ) > 0.02) {
        m_unk_1C = z;
    }

    if (this == FlashManager::GetInstance()->GetEvManager()->GetObject(5)) {
        EvAcceleration ev;
        ev.m_unk_4 = 0x10;
        ev.m_unk_8 = m_unk_14;
        ev.m_unk_C = m_unk_18;
        ev.m_unk_10 = m_unk_1C;
        ev.m_unk_14 = gx;
        ev.m_unk_18 = gy;
        ev.m_unk_1C = gz;

        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->raiseAsync(ev);
    }
}

glitch::core::position2d<int> RotateJoystick::GetPos() const
{
    int number = g_ScreenH;
    return glitch::core::position2d<int>(g_ScreenW / 2, number / 2);
}
