#include "glitch/gui/CGUIStaticText.h"
#include "functions.h"
#include "globals.h"

void glitch::gui::CGUIStaticText::setWordWrap(bool value)
{
    m_isWordWrapEnabled = value;
    breakText();
}
