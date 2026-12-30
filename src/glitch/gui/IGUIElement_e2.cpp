#include "glitch/gui/IGUIElement.h"
#include "functions.h"
#include "globals.h"

void glitch::gui::IGUIElement::setName(const char *value)
{
    m_name = value;
}

const wchar_t *glitch::gui::IGUIElement::getText() const
{
    return const_cast<wchar_t *>(m_text.c_str());
}
