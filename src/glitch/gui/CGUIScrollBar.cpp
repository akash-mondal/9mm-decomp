#include "glitch/gui/CGUIScrollBar.h"
#include "functions.h"
#include "globals.h"

int glitch::gui::CGUIScrollBar::getPos() const
{
    return m_pos;
}

int glitch::gui::CGUIScrollBar::getMax() const
{
    return m_max;
}

void glitch::gui::CGUIScrollBar::setSmallStep(int value)
{
    int number = 10;
    if (1 <= value) {
        number = value;
    }
    m_smallStep = number;
}

int glitch::gui::CGUIScrollBar::getLargeStep() const
{
    return m_largeStep;
}

int glitch::gui::CGUIScrollBar::getSmallStep() const
{
    return m_smallStep;
}

void glitch::gui::CGUIScrollBar::setLargeStep(int value)
{
    int number = 0x32;
    if (1 <= value) {
        number = value;
    }
    m_largeStep = number;
}

int glitch::gui::CGUIScrollBar::getPosFromMousePos(int value, int value2) const
{
    float amount;
    float amount2;
    int number;
    if (m_horizontal) {
        amount = static_cast<float>(m_unk_14.m_unk_C - m_unk_14.m_unk_4);
        amount2 = static_cast<float>(value - m_unk_24.m_unk_0) + amount * -1.5f;
        number = m_unk_14.m_unk_8 - m_unk_14.m_unk_0;
    } else {
        amount = static_cast<float>(m_unk_14.m_unk_8 - m_unk_14.m_unk_0);
        amount2 = static_cast<float>(value2 - m_unk_24.m_unk_4) + amount * -1.5f;
        number = m_unk_14.m_unk_C - m_unk_14.m_unk_4;
    }
    return static_cast<int>(amount2 / (static_cast<float>(number) + amount * -3.0f) * static_cast<float>(m_max));
}
