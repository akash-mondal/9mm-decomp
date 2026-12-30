#include "game/FlashJoystick.h"
#include "game/CGameSettings.h"
#include "glitch/core/rect.h"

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
    bounds.m_unk_0 = 0;
    bounds.m_unk_4 = 0;
    bounds.m_unk_8 = 0;
    bounds.m_unk_C = 0;
    m_unk_94.GetBounds(bounds);
    m_unk_94.GetPosition(m_unk_10, m_unk_14);
    m_unk_18 = (bounds.m_unk_8 - bounds.m_unk_0) / 2;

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
