#include "game/FlashJoystick.h"
#include "game/CBulletTime.h"
#include "game/EvStickMove.h"
#include "game/GlobalEventManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/vector2d.h"
#include "functions.h"
#include "globals.h"

extern int *g_005146a8;
extern GlobalEventManager **g_005146e0;

static float ScaleMoveAxis(int value)
{
    if (__builtin_abs(value) > 40)
        return value < 0 ? -1.0f : 1.0f;
    return static_cast<float>(value) / 40.0f;
}

void FlashJoystick::Move(int x, int y)
{
    glitch::core::vector2d<float> offset;
    offset.X = static_cast<float>(m_unk_10) - x;
    offset.Y = static_cast<float>(m_unk_14) - y;

    if (__builtin_sqrtf(offset.X * offset.X + offset.Y * offset.Y) > 45.0f) {
        offset.normalize();
        offset.X *= 45.0f;
        offset.Y *= 45.0f;
    }

    m_unk_1C.SetPosition(static_cast<int>(static_cast<float>(m_unk_10) - offset.X),
                         static_cast<int>(static_cast<float>(m_unk_14) - offset.Y));
    m_unk_44.SetPosition(static_cast<int>(static_cast<float>(m_unk_10) - offset.X),
                         static_cast<int>(static_cast<float>(m_unk_14) - offset.Y));
    m_unk_6C.SetPosition(static_cast<int>(static_cast<float>(m_unk_10) - offset.X),
                         static_cast<int>(static_cast<float>(m_unk_14) - offset.Y));
    RaiseMoveEvent(static_cast<int>(-offset.X), static_cast<int>(-offset.Y));
}

bool FlashJoystick::IsPointIn(int x, int y) const
{
    int deltaX = x - m_leftBoarder;
    int deltaY = y - *g_005146a8;
    float distance = static_cast<float>(static_cast<int>(
        __builtin_sqrt(static_cast<double>(deltaX * deltaX + deltaY * deltaY))));
    return distance > 45.0f && distance < static_cast<float>(m_unk_C8);
}

FlashJoystick::~FlashJoystick()
{
}

void FlashJoystick::RaiseMoveEvent(int x, int y)
{
    EvStickMove event;
    event.m_unk_4 = EVENT_STICK_MOVE;
    event.m_x = ScaleMoveAxis(x);
    event.m_y = ScaleMoveAxis(y);

    GlobalEventManager **manager = g_005146e0;
    if (!*manager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 107,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    (*manager)->raiseSync(event);
}

void FlashJoystick::Update()
{
    CBulletTime **bulletTime = static_cast<CBulletTime **>(&CBulletTime::Singleton);
    int number = m_unk_BC;
    if (!number) {
        return;
    }
    if (!CBulletTime::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    }
    CBulletTime *bulletTime2 = *bulletTime;
    number -= bulletTime2->GetTimeDelta();
    m_unk_BC = number;
    if (number <= 999) {
        m_unk_1C.SetAlpha(static_cast<float>(number) / 1e+03f * m_alpha);
        m_unk_94.SetAlpha(static_cast<float>(m_unk_BC) / 1e+03f * m_alpha);
    }
    if (m_unk_BC < 0) {
        m_unk_BC = 0;
    }
}

void FlashJoystick::FadeIn()
{
    m_unk_BC = 0;
    m_unk_1C.SetAlpha(m_alpha);
    m_unk_94.SetAlpha(m_alpha);
}

void FlashJoystick::OnStateChange(eState)
{
    switch (m_unk_4) {
    case E_STATE_0:
        m_unk_1C.SetVisible(true);
        m_unk_94.SetVisible(true);
        m_unk_1C.GotoFrame("activated", true);
        m_unk_94.GotoFrame("activated", true);
        break;
    case E_STATE_1:
    case E_STATE_4:
        m_unk_1C.SetVisible(false);
        m_unk_94.SetVisible(false);
        break;
    case E_STATE_2:
        m_unk_1C.GotoFrame("pressed", true);
        m_unk_94.GotoFrame("pressed", true);
        break;
    case E_STATE_3:
        ReturnToInitPos();
        SetState(E_STATE_0);
        break;
    default:
        break;
    }
}

void FlashJoystick::ReturnToInitPos()
{
    RaiseReleaseEvent();
    m_unk_1C.SetPosition(m_unk_10, m_unk_14);
    m_unk_44.SetPosition(m_unk_10, m_unk_14);
    m_unk_6C.SetPosition(m_unk_10, m_unk_14);
}

void FlashJoystick::ForceActiveState()
{
    m_unk_1C.SetVisible(true);
    m_unk_94.SetVisible(true);
    m_unk_1C.GotoFrame("activated", true);
    m_unk_94.GotoFrame("activated", true);
}

glitch::core::position2d<int> FlashJoystick::GetPos() const
{
    return glitch::core::position2d<int>(m_unk_10, m_unk_14);
}

void FlashJoystick::SetLeftBoarder(int leftBoarder)
{
    m_leftBoarder = leftBoarder;
}

void FlashJoystick::SetAlpha(float alpha)
{
    m_alpha = alpha;
}

void FlashJoystick::FadeOut()
{
    m_unk_BC = 2000;
}
