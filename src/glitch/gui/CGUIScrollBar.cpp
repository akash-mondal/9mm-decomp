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
