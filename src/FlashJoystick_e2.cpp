#include "game/FlashJoystick.h"
#include "game/FlashManager.h"
#include "game/EvStickReleased.h"
#include "game/GlobalEventManager.h"
#include "Menus/HudState.h"
#include "glitch/core/rect.h"

extern int g_ScreenW;
extern int g_ScreenH;

void FlashJoystick::SetPos(int x, int y)
{
    const int margin = m_unk_18;
    x = std::min(std::max(x, margin), g_ScreenW - margin);
    y = std::min(std::max(y, margin), g_ScreenH - margin);

    m_unk_10 = x;
    m_unk_14 = y;
    m_unk_1C.SetPosition(x, y);
    m_unk_44.SetPosition(x, y);
    m_unk_6C.SetPosition(x, y);
    m_unk_94.SetPosition(x, y);

    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetRadar()->SetPosition(x, y);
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
