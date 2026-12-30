#include "glitch/gui/CGUIStaticText.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIFont.h"

void glitch::gui::CGUIStaticText::setWordWrap(bool value)
{
    m_isWordWrapEnabled = value;
    breakText();
}

void glitch::gui::CGUIStaticText::updateAbsolutePosition()
{
    glitch::gui::IGUIElement::updateAbsolutePosition();
    breakText();
}

void glitch::gui::CGUIStaticText::setText(const wchar_t *value)
{
    m_text = value;
    breakText();
}

void glitch::gui::CGUIStaticText::setOverrideFont(glitch::gui::IGUIFont *value)
{
    glitch::gui::IGUIFont *guiFont = m_overrideFont;
    if (guiFont == value) {
        return;
    }
    if (guiFont) {
        guiFont->drop();
    }
    m_overrideFont = value;
    if (value) {
        value->m_refCounter = value->m_refCounter + 1;
    }
    breakText();
}
