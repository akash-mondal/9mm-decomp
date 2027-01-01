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

static inline void SetElementPosition(FlashManager *manager, const std::vector<std::string> &names, const std::vector<glitch::core::position2d<int> > &positions, int index)
{
    manager->SetPosition(names[index].c_str(), positions[index].X, positions[index].Y);
}

static inline glitch::core::position2d<int> &GetPosition(std::vector<glitch::core::position2d<int> > &positions, int index)
{
    return positions[index];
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

    if (!m_unk_184) {
        for (int index = 0; index < m_unk_1C.size(); ++index) {
            if (index == contentIndex) {
                glitch::core::position2d<int> &position = GetPosition(m_unk_1C, index);
                position.X = m_unk_158;
                position.Y = m_unk_15C;
                if (setPositions)
                    SetElementPosition(manager, m_unk_10, m_unk_1C, index);
            } else if (index < contentIndex) {
                GetPosition(m_unk_1C, index).X = m_unk_158 - (contentIndex - index) * (m_unk_138.getWidth() + m_unk_130 / xScale);
                GetPosition(m_unk_1C, index).Y = m_unk_15C;
                SetElementPosition(manager, m_unk_10, m_unk_1C, index);
            } else if (index > contentIndex) {
                GetPosition(m_unk_1C, index).X = m_unk_158 + (index - contentIndex) * (m_unk_138.getWidth() + m_unk_130 / xScale);
                GetPosition(m_unk_1C, index).Y = m_unk_15C;
                SetElementPosition(manager, m_unk_10, m_unk_1C, index);
            }
        }
    } else {
        for (int index = 0; index < m_unk_1C.size(); ++index) {
            if (index == contentIndex) {
                glitch::core::position2d<int> &position = GetPosition(m_unk_1C, index);
                position.X = m_unk_158;
                position.Y = m_unk_15C;
                if (setPositions)
                    SetElementPosition(manager, m_unk_10, m_unk_1C, index);
            } else if (index < contentIndex) {
                GetPosition(m_unk_1C, index).X = m_unk_158;
                GetPosition(m_unk_1C, index).Y = m_unk_15C - (contentIndex - index) * (m_unk_138.getHeight() + m_unk_130 / yScale);
                SetElementPosition(manager, m_unk_10, m_unk_1C, index);
            } else if (index > contentIndex) {
                GetPosition(m_unk_1C, index).X = m_unk_158;
                GetPosition(m_unk_1C, index).Y = m_unk_15C + (index - contentIndex) * (m_unk_138.getHeight() + m_unk_130 / yScale);
                SetElementPosition(manager, m_unk_10, m_unk_1C, index);
            }
        }
        if (showAll) {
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
