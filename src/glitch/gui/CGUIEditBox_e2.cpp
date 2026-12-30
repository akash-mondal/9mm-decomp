#include "glitch/gui/CGUIEditBox.h"
#include "functions.h"
#include "globals.h"

void glitch::gui::CGUIEditBox::setWordWrap(bool value)
{
    m_isWordWrapEnabled = value;
    breakText();
}
