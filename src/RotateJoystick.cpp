#include "game/EvAcceleration.h"
#include "game/RotateJoystick.h"
#include "glitch/core/position2d.h"
#include "game/FlashEventManager.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "glitch/core/irrMath.h"
#include <cmath>

extern int g_ScreenW;
extern int g_ScreenH;

// inline in the header of the original
HEADER_INLINE void FlashEventableObject::SetState(int state)
{
    switch (m_unk_8)
    {
    case 1:
    case 2:
    case 11:
    case 13:
    case 15:
    case 16:
    case 17:
        m_unk_4 = E_STATE_4;
        return;
    }

    eState previousState = m_unk_4;
    if (state != previousState)
    {
        m_unk_4 = static_cast<eState>(state);
        OnStateChange(previousState);
    }
}

static const double MIN_CHANGE = 0.02;

int EvAcceleration::GetSize() const
{
    return 0x20;
}

void RotateJoystick::SetPos(int, int)
{
}

RotateJoystick::RotateJoystick()
{
    m_unk_8 = 5;
    SetState(E_STATE_0);
    m_unk_20.UpperLeftCorner.X = 0;
    m_unk_20.UpperLeftCorner.Y = 0;
    m_unk_20.LowerRightCorner.X = g_ScreenW;
    m_unk_20.LowerRightCorner.Y = g_ScreenH;
    m_unk_C = 2;
}

void RotateJoystick::onEvent(float x, float y, float z, float rotationX, float rotationY, float rotationZ)
{
    float diffX = m_unk_14.X - x;
    if (diffX < 0.0f) {
        diffX = -diffX;
    }
    if (diffX > MIN_CHANGE) {
        m_unk_14.X = x;
    }

    float diffY = m_unk_14.Y - y;
    if (diffY < 0.0f) {
        diffY = -diffY;
    }
    if (diffY > MIN_CHANGE) {
        m_unk_14.Y = y;
    }

    float diffZ = m_unk_14.Z - z;
    if (diffZ < 0.0f) {
        diffZ = -diffZ;
    }
    if (diffZ > MIN_CHANGE) {
        m_unk_14.Z = z;
    }

    if (this == FlashManager::GetInstance()->GetEvManager()->GetObject(5)) {
        SAxes rotation;
        EvAcceleration event(m_unk_14, rotation);
        rotation.X = rotationX;
        rotation.Y = rotationY;
        rotation.Z = rotationZ;
        if (!GlobalEventManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        GlobalEventManager::Singleton->raiseAsync(event);
    }
}

bool RotateJoystick::IsPointIn(int x, int y) const
{
    return m_unk_20.isPointInside(glitch::core::position2d<int>(x, y));
}

RotateJoystick::~RotateJoystick()
{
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

glitch::core::position2d<int> RotateJoystick::GetPos() const
{
    int number = g_ScreenH;
    return glitch::core::position2d<int>(g_ScreenW / 2, number / 2);
}

void RotateJoystick::Move(int, int)
{
}

void RotateJoystick::Update()
{
}
