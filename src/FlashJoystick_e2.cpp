#include "game/FlashJoystick.h"
#include "game/FlashManager.h"
#include "game/EvStickReleased.h"
#include "game/GlobalEventManager.h"
#include "Menus/HudState.h"
#include "glitch/core/rect.h"
#include "functions.h"
#include "globals.h"

extern int g_ScreenW;
extern int g_ScreenH;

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
        m_unk_18 = (bounds.m_unk_8 - bounds.m_unk_0) / 2;
    }
}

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
