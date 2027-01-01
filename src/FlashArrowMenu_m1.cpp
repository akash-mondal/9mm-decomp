#include "game/FlashArrowMenu.h"
#include "game/FlashManager.h"
#include "glitch/core/position2d.h"

int FlashArrowMenu::DetermineActiveIndexAfterSlide()
{
    if (m_unk_10.empty() || m_unk_1C.begin() == m_unk_1C.end())
        return -1;

    const int count = (int)m_unk_10.size();
    if (count != (int)m_unk_1C.size())
        return -1;

    const int current = m_currentMenuIndex;
    int bestIndex = -1;

    if (m_unk_184)
    {
        int bestDistance = -1;
        const int step = m_unk_170;
        for (int index = current + step;
             index >= 0 && index < count;
             index += step)
        {
            const glitch::core::position2d<int> &item = m_unk_1C[index];
            if (bestDistance == -1)
            {
                const int difference = m_unk_15C - item.Y;
                bestDistance = difference < 0 ? -difference : difference;
                bestIndex = index;
            }
            else
            {
                const int difference = m_unk_15C - item.Y;
                const int distance = difference < 0 ? -difference : difference;
                if (distance < bestDistance)
                {
                    bestDistance = distance;
                    bestIndex = index;
                }
            }
        }
    }
    else
    {
        int bestDistance = -1;
        const int step = m_unk_170;
        for (int index = current + step;
             index >= 0 && index < count;
             index += step)
        {
            const glitch::core::position2d<int> &item = m_unk_1C[index];
            if (bestDistance == -1)
            {
                const int difference = m_unk_158 - item.X;
                bestDistance = difference < 0 ? -difference : difference;
                bestIndex = index;
            }
            else
            {
                const int difference = m_unk_158 - item.X;
                const int distance = difference < 0 ? -difference : difference;
                if (distance < bestDistance)
                {
                    bestDistance = distance;
                    bestIndex = index;
                }
            }
        }
    }

    if (bestIndex >= 0 && bestIndex < count)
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
    const float yScale = manager->m_unk_B8;
    const float xScale = manager->m_unk_B4;

    if (!m_unk_184)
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

            const float spacing = (float)(m_unk_138.LowerRightCorner.X - m_unk_138.UpperLeftCorner.X) + (float)m_unk_130 / xScale;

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

            m_unk_1C[index].X = m_unk_158;
            const float spacing = (float)(m_unk_138.LowerRightCorner.Y - m_unk_138.UpperLeftCorner.Y) + (float)m_unk_130 / yScale;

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
}

FlashArrowMenu::~FlashArrowMenu()
{
}

FlashArrowMenu::FlashArrowMenu(const char *firstButtonText, int firstButtonFrame,
                               const char *secondButtonText, int secondButtonFrame,
                               std::vector<std::string> &items, int itemSpacing,
                               int initialIndex, bool unkFlag, int offset, bool isVertical)
    : m_unk_10(items),
      m_unk_1C(),
      m_unk_28(secondButtonText, secondButtonFrame, NULL, -1, false, false),
      m_unk_A4(firstButtonText, firstButtonFrame, NULL, -1, false, false),
      m_unk_120(),
      m_unk_124(),
      m_unk_130(itemSpacing),
      m_unk_138(),
      m_unk_148(),
      m_unk_158(0),
      m_unk_15C(0),
      m_isSlideingNow(false),
      m_unk_164(0),
      m_unk_168(0),
      m_unk_16C(0),
      m_unk_17C(-1),
      m_unk_180(-1),
      m_unk_184(isVertical),
      m_unk_188(0),
      m_unk_18C(0),
      m_direction(false)
{
    m_unk_C = 0xc;
    m_unk_160 = unkFlag;
    if (unkFlag) {
        m_unk_178 = offset;
        m_unk_8 = offset;
    }
    m_unk_12C = initialIndex;
    m_currentMenuIndex = initialIndex;
    InitMenu(false, true, false);
}
