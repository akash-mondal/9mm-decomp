#include "glitch/ps/PSConstants.h"
#include "std.h"
#include "glitch/core/position2d.h"
#include "game/StanceButton.h"



StanceButton::StanceButton(const char *name, const char *pressedName, int buttonId)
    : m_unk_60(false)
{
    m_unk_10[0] = name;
    m_unk_10[1] = pressedName;
    m_unk_8 = buttonId;
    SetState(E_STATE_0);
    m_unk_C = 0;
    m_unk_10[1].GetBounds(m_bounds);
}

glitch::core::position2d<int> StanceButton::GetPos() const
{
    glitch::core::position2d<int> pos;
    m_unk_10[0].GetPosition(pos.X, pos.Y);
    return pos;
}

void StanceButton::SetCrouching(bool crouching, bool)
{
    if (m_unk_60 != crouching)
        m_unk_60 = crouching;
}

void StanceButton::OnStateChange(FlashEventableObject::eState)
{
    switch (m_unk_4) {
    case E_STATE_4:
        Hide();
        break;
    case E_STATE_0:
        m_unk_10[0].GotoFrame("activated", false);
        m_unk_10[1].GotoFrame("activated", false);
        break;
    case E_STATE_1:
        Hide();
        m_unk_10[0].GotoFrame("disabled", false);
        m_unk_10[1].GotoFrame("disabled", false);
        break;
    case E_STATE_2:
        m_unk_10[0].GotoFrame("pressed", false);
        m_unk_10[1].GotoFrame("pressed", false);
        break;
    case E_STATE_3:
        m_unk_10[0].GotoFrame("released", false);
        m_unk_10[1].GotoFrame("released", false);
        SetState(E_STATE_0);
        break;
    default:
        break;
    }
}

StanceButton::~StanceButton()
{
}

void StanceButton::SetPos(int x, int y)
{
    m_unk_10[0].SetPosition(x, y);
    m_unk_10[1].SetPosition(x, y);
}

void StanceButton::Hide()
{
    m_unk_10[0].SetVisible(false);
    m_unk_10[1].SetVisible(false);
}

void StanceButton::SetPos(int x, int y, bool updateBounds)
{
    SetPos(x, y);
    if (updateBounds)
        m_unk_10[1].GetBounds(m_bounds);
}

bool StanceButton::IsPointIn(int x, int y) const
{
    return m_bounds.isPointInside(glitch::core::position2d<int>(x, y));
}

void StanceButton::SetBounds(glitch::core::recti *bounds, int centerX, int centerY)
{
    const int width = bounds->LowerRightCorner.X - bounds->UpperLeftCorner.X;
    const int height = bounds->LowerRightCorner.Y - bounds->UpperLeftCorner.Y;

    bounds->UpperLeftCorner.X = centerX - width / 2;
    bounds->UpperLeftCorner.Y = centerY - height / 2;
    bounds->LowerRightCorner.X = centerX + width / 2;
    bounds->LowerRightCorner.Y = centerY + height / 2;
}

glitch::core::recti &StanceButton::GetBounds()
{
    return m_bounds;
}

void StanceButton::Update()
{
}

void StanceButton::Move(int, int)
{
}

// place unknown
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
