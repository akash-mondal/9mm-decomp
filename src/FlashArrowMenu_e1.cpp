#include "game/FlashArrowMenu.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"

void FlashArrowMenu::Move(int, int)
{
}

void FlashArrowMenu::SetBounds(int, int, int, int, bool)
{
}

void FlashArrowMenu::SetPos(int, int)
{
}

int FlashArrowMenu::GetCurrentMenuIndex()
{
    return m_currentMenuIndex;
}

bool FlashArrowMenu::IsSlideingNow()
{
    return m_isSlideingNow;
}

void FlashArrowMenu::SetOffset(int x, int y)
{
    m_unk_188 = x;
    m_unk_18C = y;
}

void FlashArrowMenu::SetDirection(bool direction)
{
    m_direction = direction;
}

int FlashArrowMenu::GetItemCount()
{
    return static_cast<int>(m_unk_10.size());
}

bool FlashArrowMenu::IsPointIn(int x, int y) const
{
    if (!m_unk_160)
        return true;

    return x >= m_unk_148.m_unk_0 && y >= m_unk_148.m_unk_4 &&
           x <= m_unk_148.m_unk_8 && y <= m_unk_148.m_unk_C;
}

void FlashArrowMenu::SetActiveSpot(std::string spot)
{
    FlashManager::GetInstance()->GetBounds(m_unk_148, spot.c_str());
    m_unk_158 = (m_unk_148.m_unk_0 + m_unk_148.m_unk_8) / 2;
    m_unk_15C = (m_unk_148.m_unk_4 + m_unk_148.m_unk_C) / 2;
}

void FlashArrowMenu::InterpolateTo()
{
    if (m_unk_10.empty())
        return;
    if (m_unk_1C.empty() || m_unk_10.size() != m_unk_1C.size())
        return;

    int startX;
    int startY;
    int targetX;
    int targetY;
    FlashManager::GetInstance()->GetPosition(m_unk_10[m_unk_12C].c_str(), startX, startY);
    FlashManager::GetInstance()->GetPosition(m_unk_10[m_currentMenuIndex].c_str(), targetX, targetY);

    m_unk_163 = true;
    int delta = m_unk_184 ? targetY - startY : targetX - startX;
    m_unk_164 = delta < 0 ? -delta : delta;
    m_unk_16C = 300;
}

void FlashArrowMenu::UpdateContentPositions(int offset)
{
    if (m_unk_10.empty())
        return;
    if (m_unk_1C.empty() || m_unk_10.size() != m_unk_1C.size())
        return;

    FlashManager *manager = FlashManager::GetInstance();
    if (m_unk_184) {
        for (size_t i = 0; i < m_unk_1C.size(); ++i) {
            m_unk_1C[i].Y += offset;
            manager->SetPosition(m_unk_10[i].c_str(), m_unk_1C[i].X, m_unk_1C[i].Y);
        }
    } else {
        for (size_t i = 0; i < m_unk_1C.size(); ++i) {
            m_unk_1C[i].X += offset;
            manager->SetPosition(m_unk_10[i].c_str(), m_unk_1C[i].X, m_unk_1C[i].Y);
        }
    }
}

void FlashArrowMenu::Slide(int first, int second)
{
    int target = m_unk_184 ? second : first;
    if (m_unk_17C == -1 && m_unk_180 == -1) {
        m_unk_17C = target;
        m_unk_180 = target;
        return;
    }

    m_unk_17C = target;
    if (target == m_unk_180)
        return;

    m_isSlideingNow = true;
    UpdateContentPositions(target - m_unk_180);
    m_unk_180 = target;
}

void FlashArrowMenu::ResetInitialContentPos()
{
    SetContentPositions(m_currentMenuIndex, true, false);
}
