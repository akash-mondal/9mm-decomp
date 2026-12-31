#include "game/FlashArrowMenu.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"
#include "functions.h"
#include "globals.h"

static unsigned int RawStringCount(const std::vector<std::string> &items)
{
    const char *start = reinterpret_cast<const char *>(items.begin().base());
    const char *finish = reinterpret_cast<const char *>(items.end().base());
    return static_cast<unsigned int>((finish - start) >> 2);
}

static unsigned int RawPositionCount(const std::vector<glitch::core::position2d<int> > &positions)
{
    const char *start = reinterpret_cast<const char *>(positions.begin().base());
    const char *finish = reinterpret_cast<const char *>(positions.end().base());
    return static_cast<unsigned int>((finish - start) >> 3);
}

FlashArrowMenu::~FlashArrowMenu()
{
}

void FlashArrowMenu::ResetInitialContentPos()
{
    SetContentPositions(m_currentMenuIndex, true, false);
}

void FlashArrowMenu::Slide(int first, int second)
{
    if (!m_unk_184) {
        if (m_unk_17C == -1 && m_unk_180 == -1) {
            m_unk_17C = first;
            m_unk_180 = first;
            return;
        }
        m_unk_17C = first;
        if (m_unk_180 == first)
            return;
        m_isSlideingNow = true;
    } else {
        if (m_unk_17C == -1 && m_unk_180 == -1) {
            m_unk_17C = second;
            m_unk_180 = second;
            return;
        }
        m_unk_17C = second;
        if (m_unk_180 == second)
            return;
        m_isSlideingNow = true;
        first = second;
    }
    UpdateContentPositions(first - m_unk_180);
    m_unk_180 = m_unk_17C;
}

void FlashArrowMenu::UpdateContentPositions(int offset)
{
    if (m_unk_10.empty())
        return;
    if (m_unk_1C.empty() || m_unk_10.size() != m_unk_1C.size())
        return;

    FlashManager *manager = FlashManager::GetInstance();
    unsigned int positionIndex = 0;
    unsigned int stringIndex = 0;
    if (m_unk_184) {
        for (; positionIndex < RawPositionCount(m_unk_1C); positionIndex++) {
            m_unk_1C[positionIndex].Y += offset;
            manager->SetPosition(m_unk_10[positionIndex].c_str(),
                                 m_unk_1C[positionIndex].X,
                                 m_unk_1C[positionIndex].Y);
        }
    } else {
        for (; stringIndex < RawPositionCount(m_unk_1C); stringIndex++) {
            m_unk_1C[stringIndex].X += offset;
            manager->SetPosition(m_unk_10[stringIndex].c_str(),
                                 m_unk_1C[stringIndex].X,
                                 m_unk_1C[stringIndex].Y);
        }
    }
}

void FlashArrowMenu::InterpolateTo()
{
    if (m_unk_10.size() == 0 || m_unk_1C.size() == 0)
        return;
    if (m_unk_10.size() != m_unk_1C.size())
        return;

    int startX;
    int startY;
    int targetX;
    int targetY;
    FlashManager::GetInstance()->GetPosition(m_unk_10[m_unk_12C].c_str(), startX, startY);
    FlashManager::GetInstance()->GetPosition(m_unk_10[m_currentMenuIndex].c_str(), targetX, targetY);

    m_unk_163 = true;
    int delta;
    if (!m_unk_184)
        delta = targetX - startX;
    else
        delta = targetY - startY;
    m_unk_164 = delta < 0 ? -delta : delta;
    m_unk_16C = 300;
}

void FlashArrowMenu::SetActiveSpot(std::string spot)
{
    FlashManager::GetInstance()->GetBounds(m_unk_148, spot.c_str());
    int centerY = (m_unk_148.m_unk_4 + m_unk_148.m_unk_C) / 2;
    int centerX = (m_unk_148.m_unk_0 + m_unk_148.m_unk_8) / 2;
    m_unk_158 = centerX;
    m_unk_15C = centerY;
}

bool FlashArrowMenu::IsPointIn(int x, int y) const
{
    if (!m_unk_160)
        return true;
    const int px = x;
    const int py = y;
    return px >= m_unk_148.m_unk_0 && py >= m_unk_148.m_unk_4 &&
           px <= m_unk_148.m_unk_8 && py <= m_unk_148.m_unk_C;
}

int FlashArrowMenu::GetItemCount()
{
    return static_cast<int>(m_unk_10.size());
}

void FlashArrowMenu::SetDirection(bool direction)
{
    m_direction = direction;
}

void FlashArrowMenu::SetOffset(int x, int y)
{
    m_unk_188 = x;
    m_unk_18C = y;
}

bool FlashArrowMenu::IsSlideingNow()
{
    return m_isSlideingNow;
}

int FlashArrowMenu::GetCurrentMenuIndex()
{
    return m_currentMenuIndex;
}

void FlashArrowMenu::SetPos(int, int)
{
}

void FlashArrowMenu::SetBounds(int, int, int, int, bool)
{
}

void FlashArrowMenu::Move(int, int)
{
}
