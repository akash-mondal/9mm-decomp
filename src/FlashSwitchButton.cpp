#include "game/FlashSwitchButton.h"
#include "game/FlashManager.h"
#include "game/FlashEventableObject.h"
#include "functions.h"
#include "globals.h"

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

FlashSwitchButton::FlashSwitchButton(bool on, int id, const char *onClip, const char *offClip)
{
    m_unk_10 = !on;
    m_unk_8 = id;
    m_unk_14 = onClip;
    m_unk_18 = offClip;
    SetState(E_STATE_0);
    m_unk_C = 5;
}

void FlashSwitchButton::Move(int value, int value2)
{
}

void FlashSwitchButton::On(bool enabled)
{
    m_unk_10 = !enabled;
}

bool FlashSwitchButton::IsOn() const
{
    return static_cast<bool>(m_unk_10 ^ 1);
}

FlashSwitchButton::~FlashSwitchButton()
{
}

void FlashSwitchButton::SetBounds(int value, int value2, int value3, int value4, bool enabled)
{
    m_bounds.UpperLeftCorner.X = value - value3 / 2;
    m_bounds.UpperLeftCorner.Y = value2 - value4 / 2;
    m_bounds.LowerRightCorner.X = value3 / 2 + value;
    m_bounds.LowerRightCorner.Y = value4 / 2 + value2;
    if (enabled) {
        char *text = const_cast<char *>(m_unk_14.c_str());
        FlashManager::GetInstance()->SetPosition(text, value, value2);
        char *text2 = const_cast<char *>(m_unk_18.c_str());
        FlashManager::GetInstance()->SetPosition(text2, value, value2);
    }
}

void FlashSwitchButton::SetPos(int value, int value2)
{
    char *text = const_cast<char *>(m_unk_14.c_str());
    FlashManager::GetInstance()->SetPosition(text, value, value2);
    text = const_cast<char *>(m_unk_18.c_str());
    FlashManager::GetInstance()->SetPosition(text, value, value2);
    SetBounds(value, value2, m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X, m_bounds.LowerRightCorner.Y - m_bounds.UpperLeftCorner.Y, 0);
}

bool FlashSwitchButton::IsPointIn(int x, int y) const
{
    return m_bounds.isPointInside(glitch::core::position2d<int>(x, y));
}

glitch::core::position2d<int> FlashSwitchButton::GetPos() const
{
    glitch::core::position2d<int> pos;
    pos.X = (m_bounds.LowerRightCorner.X - m_bounds.UpperLeftCorner.X) / 2 + m_bounds.UpperLeftCorner.X;
    pos.Y = (m_bounds.LowerRightCorner.Y - m_bounds.UpperLeftCorner.Y) / 2 + m_bounds.UpperLeftCorner.X;
    return pos;
}

void FlashSwitchButton::Update()
{
    if (!m_unk_10) {
        switch (m_unk_4) {
        case E_STATE_1:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->GotoFrame(m_unk_14.c_str(), "disabled", true);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            return;
        case E_STATE_0:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->GotoFrame(m_unk_14.c_str(), "activated", true);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            return;
        case E_STATE_2:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->GotoFrame(m_unk_14.c_str(), "pressed", true);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            return;
        case E_STATE_3:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), true, false);
            FlashManager::GetInstance()->GotoFrame(m_unk_14.c_str(), "released", true);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            m_unk_4 = E_STATE_0;
            m_unk_10 = !m_unk_10;
            return;
        case E_STATE_4:
            FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
            FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
            return;
        default:
            return;
        }
    }

    switch (m_unk_4) {
    case E_STATE_4:
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), false, false);
        return;
    case E_STATE_1:
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_18.c_str(), "disabled", true);
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        return;
    case E_STATE_0:
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_18.c_str(), "activated", true);
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        return;
    case E_STATE_2:
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_18.c_str(), "pressed", true);
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        return;
    case E_STATE_3:
        FlashManager::GetInstance()->SetVisible(m_unk_18.c_str(), true, false);
        FlashManager::GetInstance()->GotoFrame(m_unk_18.c_str(), "released", true);
        FlashManager::GetInstance()->SetVisible(m_unk_14.c_str(), false, false);
        m_unk_4 = E_STATE_0;
        m_unk_10 = !m_unk_10;
        return;
    default:
        return;
    }
}

void FlashEventableObject::SetBounds(glitch::core::recti *recti2, int value, int value2)
{
}
