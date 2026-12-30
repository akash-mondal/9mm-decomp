#include "glitch/gui/CGUIEditBox.h"
#include "functions.h"
#include "globals.h"

bool glitch::gui::CGUIEditBox::isMultiLineEnabled() const
{
    return m_multiLine;
}

unsigned int glitch::gui::CGUIEditBox::getMax() const
{
    return m_max;
}
