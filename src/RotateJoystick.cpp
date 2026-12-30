#include "game/RotateJoystick.h"
#include "glitch/core/position2d.h"

extern int *g_005146a8;
extern int *g_005146c8;
extern char vt_005209a8[];
extern char vt_005209e8[];

void RotateJoystick::Update()
{
}

void RotateJoystick::Move(int, int)
{
}

glitch::core::position2d<int> RotateJoystick::GetPos() const
{
    return glitch::core::position2d<int>(*g_005146c8 / 2, *g_005146a8 / 2);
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

void RotateJoystick::AttachMoveEvent(int first, int second, int third)
{
    SimpleEvent event;
    event.m_unk_0 = first;
    event.m_unk_4 = second;
    event.m_unk_8 = third;
    m_unk_30.push_back(event);
}

RotateJoystick::~RotateJoystick()
{
}

bool RotateJoystick::IsPointIn(int x, int y) const
{
    return x >= m_unk_20 && y >= m_unk_24 && x <= m_unk_28 && y <= m_unk_2C;
}

RotateJoystick::RotateJoystick()
    : FlashEventableObject()
    , GyroscopeControl()
{
    *reinterpret_cast<void **>(this) = vt_005209a8;
    *reinterpret_cast<void **>(static_cast<GyroscopeControl *>(this)) = vt_005209e8;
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

void RotateJoystick::SetPos(int, int)
{
}
