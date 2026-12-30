#include "std.h"
#include "glitch/core/position2d.h"
#include "game/StanceButton.h"

extern void *g_00520e68;

void StanceButton::Move(int, int)
{
}

void StanceButton::Update()
{
}

glitch::core::recti &StanceButton::GetBounds()
{
    return m_bounds;
}

void StanceButton::SetBounds(glitch::core::recti *bounds, int centerX, int centerY)
{
    const int halfWidth = (bounds->m_unk_8 - bounds->m_unk_0) / 2;
    const int halfHeight = (bounds->m_unk_C - bounds->m_unk_4) / 2;

    bounds->m_unk_0 = centerX - halfWidth;
    bounds->m_unk_4 = centerY - halfHeight;
    bounds->m_unk_8 = centerX + halfWidth;
    bounds->m_unk_C = centerY + halfHeight;
}

bool StanceButton::IsPointIn(int x, int y) const
{
    return x >= m_bounds.m_unk_0 && y >= m_bounds.m_unk_4 &&
           x <= m_bounds.m_unk_8 && y <= m_bounds.m_unk_C;
}

void StanceButton::SetPos(int x, int y, bool updateBounds)
{
    SetPos(x, y);
    if (updateBounds)
        m_unk_38.GetBounds(m_bounds);
}

void StanceButton::Hide()
{
    m_unk_10.SetVisible(false);
    m_unk_38.SetVisible(false);
}

void StanceButton::SetPos(int x, int y)
{
    m_unk_10.SetPosition(x, y);
    m_unk_38.SetPosition(x, y);
}

StanceButton::~StanceButton()
{
}

void StanceButton::OnStateChange(FlashEventableObject::eState)
{
    switch (m_unk_4) {
    case E_STATE_0:
        m_unk_10.GotoFrame("activated", false);
        m_unk_38.GotoFrame("activated", false);
        break;
    case E_STATE_1:
        Hide();
        m_unk_10.GotoFrame("disabled", false);
        m_unk_38.GotoFrame("disabled", false);
        break;
    case E_STATE_2:
        m_unk_10.GotoFrame("pressed", false);
        m_unk_38.GotoFrame("pressed", false);
        break;
    case E_STATE_3:
        m_unk_10.GotoFrame("released", false);
        m_unk_38.GotoFrame("released", false);
        SetState(E_STATE_0);
        break;
    case E_STATE_4:
        Hide();
        break;
    default:
        break;
    }
}

void StanceButton::SetCrouching(bool crouching, bool)
{
    if (m_unk_60 != crouching)
        m_unk_60 = crouching;
}

glitch::core::position2d<int> StanceButton::GetPos() const
{
    glitch::core::position2d<int> pos;
    m_unk_10.GetPosition(pos.X, pos.Y);
    return pos;
}

StanceButton::StanceButton(const char *name, const char *pressedName, int buttonId)
{
    m_unk_60 = false;
    m_bounds.m_unk_0 = 0;
    m_bounds.m_unk_4 = 0;
    m_bounds.m_unk_8 = 0;
    m_bounds.m_unk_C = 0;
    m_unk_10 = name;
    m_unk_38 = pressedName;
    m_unk_8 = buttonId;

    switch (buttonId) {
    case 1:
    case 2:
    case 11:
    case 13:
    case 15:
    case 16:
    case 17:
        m_unk_4 = E_STATE_4;
        break;
    default:
        SetState(E_STATE_0);
        break;
    }

    m_unk_C = 0;
    m_unk_38.GetBounds(m_bounds);
    *reinterpret_cast<void **>(this) = &g_00520e68;
}
