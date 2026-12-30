#include "glitch/gui/CGUIEditBox.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIFont.h"

void glitch::gui::CGUIEditBox::setWordWrap(bool value)
{
    m_isWordWrapEnabled = value;
    breakText();
}

void glitch::gui::CGUIEditBox::updateAbsolutePosition()
{
    glitch::gui::IGUIElement::updateAbsolutePosition();
    breakText();
}

void glitch::gui::CGUIEditBox::setOverrideFont(glitch::gui::IGUIFont *value)
{
    if (m_unk_CC) {
        m_unk_CC->drop();
    }
    m_unk_CC = value;
    if (value) {
        value->m_refCounter = value->m_refCounter + 1;
    }
    breakText();
}

void glitch::gui::CGUIEditBox::setText(const wchar_t *value)
{
    m_text = value;
    m_unk_DC = 0;
    m_unk_E0 = 0;
    m_unk_C0 = 0;
    m_unk_C4 = 0;
    breakText();
}
