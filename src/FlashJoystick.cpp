#include "game/FlashJoystick.h"
#include "game/CBulletTime.h"
#include "game/EvStickMove.h"
#include "game/GlobalEventManager.h"
#include "glitch/core/position2d.h"
#include "glitch/core/vector2d.h"
#include "functions.h"
#include "globals.h"
#include "game/FlashManager.h"
#include "game/EvStickReleased.h"
#include "Menus/HudState.h"
#include "glitch/core/rect.h"
#include "game/CGameSettings.h"


extern int g_ScreenH;

static float ScaleMoveAxis(int value)
{
    if (__builtin_abs(value) > 40)
        return value < 0 ? -1.0f : 1.0f;
    return static_cast<float>(value) / 40.0f;
}

void FlashJoystick::Move(int x, int y)
{
    glitch::core::vector2d<float> offset;
    const float dy = static_cast<float>(m_unk_14) - y;
    offset.X = static_cast<float>(m_unk_10) - x;
    offset.Y = dy;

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
    int deltaY = y - g_ScreenH;
    int deltaX = x - m_leftBoarder;
    float distance = static_cast<float>(static_cast<int>(
        __builtin_sqrt(static_cast<double>(deltaX * deltaX + deltaY * deltaY))));
    int result = distance > 45.0f;
    if (result) {
        result = distance < static_cast<float>(m_unk_C8);
    }
    return result;
}


FlashJoystick::~FlashJoystick()
{
}

void FlashJoystick::RaiseMoveEvent(int x, int y)
{
    const float sy = ScaleMoveAxis(y);
    const float sx = ScaleMoveAxis(x);
    EvStickMove event(sx, sy);

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 107,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->raiseSync(event);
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
    case E_STATE_1:
    case E_STATE_4:
        m_unk_1C.SetVisible(false);
        m_unk_94.SetVisible(false);
        break;
    case E_STATE_0:
        m_unk_1C.SetVisible(true);
        m_unk_94.SetVisible(true);
        m_unk_1C.GotoFrame("activated", true);
        m_unk_94.GotoFrame("activated", true);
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


extern int g_ScreenW;
extern int g_ScreenH;

void FlashJoystick::RaiseReleaseEvent()
{
    EvStickReleased event;
    event.m_unk_4 = EVENT_STICK_RELEASED;
    if (GlobalEventManager::Singleton == 0)
    {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 107,
            "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->raiseSync(event);
}

void FlashJoystick::SetPosition(int x, int y, bool adjust)
{
    m_unk_10 = x;
    m_unk_14 = y;
    m_unk_1C.SetPosition(x, y);
    m_unk_44.SetPosition(x, y);
    m_unk_6C.SetPosition(x, y);
    m_unk_94.SetPosition(x, y);

    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetRadar()->SetPosition(x, y);

    if (adjust)
    {
        glitch::core::rect<int> bounds(0, 0, 0, 0);
        m_unk_94.GetBounds(bounds);
        m_unk_94.GetPosition(m_unk_10, m_unk_14);
        m_unk_18 = (bounds.LowerRightCorner.X - bounds.UpperLeftCorner.X) / 2;
    }
}

void FlashJoystick::SetPos(int value, int value2)
{
    int number = m_unk_18;
    int number2 = g_ScreenW - number;
    int *items = &value;
    if (number > value) {
        items = &m_unk_18;
    }
    if (number2 <= *items) {
        items = &number2;
    }
    value = *items;
    int number3 = g_ScreenH - number;
    int *items2 = &m_unk_18;
    if (number <= value2) {
        items2 = &value2;
    }
    if (number3 <= *items2) {
        items2 = &number3;
    }
    value2 = *items2;
    m_unk_10 = value;
    m_unk_14 = value2;
    m_unk_1C.SetPosition(value, value2);
    m_unk_44.SetPosition(value, value2);
    m_unk_6C.SetPosition(value, value2);
    m_unk_94.SetPosition(value, value2);
    int number4 = value2;
    int number5 = value;
    Menus::HudState *hudState = static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
    hudState->GetRadar()->SetPosition(number5, number4);
}


extern int g_ScreenW;
extern bool Is1024x768Res();

FlashJoystick::FlashJoystick(const char *first, const char *second,
                             const char *third, const char *fourth)
    : m_unk_1C(first, false)
    , m_unk_44(second, false)
    , m_unk_6C(third, false)
    , m_unk_94(fourth, false)
{
    m_unk_BC = 2000;
    m_alpha = 0.75f;

    glitch::core::recti bounds;
    bounds.UpperLeftCorner.X = 0;
    bounds.UpperLeftCorner.Y = 0;
    bounds.LowerRightCorner.X = 0;
    bounds.LowerRightCorner.Y = 0;
    m_unk_94.GetBounds(bounds);
    m_unk_94.GetPosition(m_unk_10, m_unk_14);
    m_unk_18 = (bounds.LowerRightCorner.X - bounds.UpperLeftCorner.X) / 2;

    m_unk_8 = 0;
    eState previousState = m_unk_4;
    if (previousState) {
        m_unk_4 = E_STATE_0;
        static_cast<FlashEventableObject *>(this)->OnStateChange(previousState);
    }

    m_unk_C = 1;

    if (!CGameSettings::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53, "../../src/GameSettings.h");

    int leftBoarder = 0;
    if (CGameSettings::Singleton->m_unk_50)
        leftBoarder = g_ScreenW;
    m_leftBoarder = leftBoarder;

    m_unk_C8 = Is1024x768Res() ? 225 : 175;
}
