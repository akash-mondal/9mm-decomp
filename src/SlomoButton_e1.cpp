#include "game/SlomoButton.h"
#include "game/MpManager.h"
#include "glitch/core/irrMath.h"

glitch::core::position2d<int> SlomoButton::GetPos() const
{
    glitch::core::position2d<int> pos;
    m_unk_28.GetPosition(pos.X, pos.Y);
    return pos;
}

void SlomoButton::OnStateChange(FlashEventableObject::eState)
{
    if (MpManager::GetInstance()->IsMultiplayerGame()) {
        m_unk_4 = E_STATE_4;
        Hide();
        return;
    }

    switch (m_unk_4) {
    case E_STATE_0:
        Show();
        m_unk_28.GotoFrame("activated", true);
        m_unk_50.GotoFrame("activated", true);
        break;
    case E_STATE_1:
    case E_STATE_4:
        Hide();
        return;
    case E_STATE_2:
        m_unk_28.GotoFrame("pressed", true);
        m_unk_50.GotoFrame("pressed", true);
        break;
    case E_STATE_3:
        m_unk_28.GotoFrame("released", true);
        m_unk_50.GotoFrame("released", true);
        SetState(E_STATE_5);
        return;
    }
}

SlomoButton::~SlomoButton()
{
}

void SlomoButton::Show()
{
    m_unk_28.SetVisible(true);
    m_unk_50.SetVisible(true);
    m_unk_78.SetVisible(true);
    m_unk_F0.SetVisible(true);
}

void SlomoButton::Hide()
{
    m_unk_28.SetVisible(false);
    m_unk_50.SetVisible(false);
    m_unk_78.SetVisible(false);
    m_unk_F0.SetVisible(false);
}

void SlomoButton::Drag(int x, int y)
{
    int startY;
    int startX;
    startX = m_unk_20;
    startY = m_unk_24;
    int distance = (int)__builtin_sqrt((double)x * (double)x + (double)(y * y));
    const int maxStep = 25;
    int step = maxStep;
    if (distance <= maxStep)
        step = distance;

    float slope;
    int moveX;
    if (y != 0)
        slope = (float)glitch::core::abs_(x) / (float)glitch::core::abs_(y);
    if (y == 0 || slope == glitch::core::ROUNDING_ERROR_32) {
        moveX = x > 0 ? step : -step;
    } else {
        float radius = __builtin_sqrtf((float)(step * step) / (slope * slope + 1.0f));
        float adjustedY = radius;
        if (y <= 0)
            adjustedY = -radius;
        moveX = x >= 1 ? (int)(slope * radius) : -(int)(slope * radius);
        startY += (int)adjustedY;
    }

    m_unk_50.SetPosition(moveX + startX, startY);
}

void SlomoButton::SetPos(int x, int y)
{
    m_unk_28.SetPosition(x, y);
    m_unk_50.SetPosition(x, y);
    m_unk_78.SetPosition(x, y);
    m_unk_C8.SetPosition(x, y);
    m_unk_F0.SetPosition(x, y);
    m_unk_118.SetPosition(x, y);
    m_unk_140.SetPosition(x, y);
    m_unk_168.SetPosition(x, y);
}

void SlomoButton::ResetDrag()
{
    m_unk_50.SetPosition(m_unk_20, m_unk_24);
}

void SlomoButton::SetPos(int x, int y, bool updateBounds)
{
    m_unk_20 = x;
    m_unk_24 = y;
    SetPos(x, y);
    if (updateBounds)
        m_unk_28.GetBounds(m_bounds);
}

bool SlomoButton::IsPointIn(int x, int y) const
{
    const int px = x;
    const int py = y;
    return px >= m_bounds.m_unk_0 && py >= m_bounds.m_unk_4 &&
           px <= m_bounds.m_unk_8 && py <= m_bounds.m_unk_C;
}

void SlomoButton::SetBounds(glitch::core::recti *bounds, int x, int y)
{
    int height = bounds->m_unk_C - bounds->m_unk_4;
    int width = bounds->m_unk_8 - bounds->m_unk_0;
    int halfWidth = width / 2;
    bounds->m_unk_0 = x - halfWidth;
    int halfHeight = height / 2;
    bounds->m_unk_4 = y - halfHeight;
    bounds->m_unk_8 = x + halfWidth;
    bounds->m_unk_C = y + halfHeight;
}

glitch::core::recti &SlomoButton::GetBounds()
{
    return m_bounds;
}

void SlomoButton::Move(int, int)
{
}
