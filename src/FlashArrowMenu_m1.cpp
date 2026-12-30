#include "game/FlashArrowMenu.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"

int FlashArrowMenu::DetermineActiveIndexAfterSlide()
{
    if (m_unk_10.empty() || m_unk_1C.empty())
        return -1;

    if (m_unk_10.size() != m_unk_1C.size())
        return -1;

    const int step = m_unk_170;
    int bestDistance = -1;
    int bestIndex = -1;

    for (int index = m_currentMenuIndex + step;
         index >= 0 && index < (int)m_unk_1C.size();
         index += step)
    {
        int difference;

        if (m_unk_184)
            difference = m_unk_15C - m_unk_1C[index].Y;
        else
            difference = m_unk_158 - m_unk_1C[index].X;

        const int distance = difference < 0 ? -difference : difference;
        if (bestDistance == -1 || distance < bestDistance)
        {
            bestDistance = distance;
            bestIndex = index;
        }
    }

    if (bestIndex >= 0 && bestIndex < (int)m_unk_1C.size())
        return bestIndex;

    return -1;
}

void FlashArrowMenu::SetContentPositions(int contentIndex, bool setPositions, bool showAll)
{
    if (m_unk_10.empty() || m_unk_1C.empty())
        return;

    if (m_unk_10.size() != m_unk_1C.size())
        return;

    FlashManager *manager = FlashManager::GetInstance();
    const float xScale = manager->m_unk_B4;
    const float yScale = manager->m_unk_B8;

    if (m_unk_184)
    {
        for (size_t index = 0; index < m_unk_1C.size(); ++index)
        {
            if ((int)index == contentIndex)
            {
                m_unk_1C[index].X = m_unk_158;
                m_unk_1C[index].Y = m_unk_15C;
                if (setPositions)
                    manager->SetPosition(m_unk_10[index].c_str(), m_unk_1C[index].X, m_unk_1C[index].Y);
                continue;
            }

            m_unk_1C[index].X = m_unk_158;
            const float spacing = (float)(m_unk_138.m_unk_C - m_unk_138.m_unk_4) + (float)m_unk_130 / yScale;

            if ((int)index < contentIndex)
            {
                m_unk_1C[index].Y = (int)((float)m_unk_15C - (float)(contentIndex - (int)index) * spacing);
            }
            else
            {
                m_unk_1C[index].Y = (int)((float)m_unk_15C + (float)((int)index - contentIndex) * spacing);
            }

            manager->SetPosition(m_unk_10[index].c_str(), m_unk_1C[index].X, m_unk_1C[index].Y);
        }

        if (showAll)
        {
            FlashManager *visibleManager = FlashManager::GetInstance();
            for (size_t index = 0; index < m_unk_10.size(); ++index)
                visibleManager->SetVisible(m_unk_10[index].c_str(), true, false);
        }
    }
    else
    {
        for (size_t index = 0; index < m_unk_1C.size(); ++index)
        {
            if ((int)index == contentIndex)
            {
                m_unk_1C[index].X = m_unk_158;
                m_unk_1C[index].Y = m_unk_15C;
                if (setPositions)
                    manager->SetPosition(m_unk_10[index].c_str(), m_unk_1C[index].X, m_unk_1C[index].Y);
                continue;
            }

            const float spacing = (float)(m_unk_138.m_unk_8 - m_unk_138.m_unk_0) + (float)m_unk_130 / xScale;

            if ((int)index < contentIndex)
            {
                m_unk_1C[index].X = (int)((float)m_unk_158 - (float)(contentIndex - (int)index) * spacing);
            }
            else
            {
                m_unk_1C[index].X = (int)((float)m_unk_158 + (float)((int)index - contentIndex) * spacing);
            }

            m_unk_1C[index].Y = m_unk_15C;
            manager->SetPosition(m_unk_10[index].c_str(), m_unk_1C[index].X, m_unk_1C[index].Y);
        }
    }
}

FlashArrowMenu::FlashArrowMenu(const char *firstButtonText, int firstButtonFrame,
                               const char *secondButtonText, int secondButtonFrame,
                               std::vector<std::string> &items, int itemSpacing,
                               int initialIndex, bool unkFlag, int offset, bool isVertical)
    : m_unk_10(),
      m_unk_28(secondButtonText, secondButtonFrame, NULL, -1, false, false),
      m_unk_A4(firstButtonText, firstButtonFrame, NULL, -1, false, false)
{
}
