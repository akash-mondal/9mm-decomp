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

bool glitch::gui::CGUIEditBox::isAutoScrollEnabled() const
{
    return m_autoScroll;
}

void glitch::gui::CGUIEditBox::setAutoScroll(bool value)
{
    m_autoScroll = value;
}

bool glitch::gui::CGUIEditBox::isPasswordBox() const
{
    return m_isPasswordBox;
}

void glitch::gui::CGUIEditBox::setMultiLine(bool value)
{
    m_multiLine = value;
}

bool glitch::gui::CGUIEditBox::isWordWrapEnabled() const
{
    return m_isWordWrapEnabled;
}

void glitch::gui::CGUIEditBox::enableOverrideColor(bool enabled)
{
    m_unk_BE = enabled;
}

void glitch::gui::CGUIEditBox::setDrawBorder(bool value)
{
    m_unk_BD = value;
}

void glitch::gui::CGUIEditBox::setTextAlignment(glitch::gui::EGUI_ALIGNMENT eGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT eGUI_ALIGNMENT2)
{
    m_hTextAlign = eGUI_ALIGNMENT;
    m_vTextAlign = eGUI_ALIGNMENT2;
}

int glitch::gui::CGUIEditBox::getLineFromPos(int value)
{
    int i;
    if (!m_isWordWrapEnabled && !m_multiLine) {
        return 0;
    }
    int *items = &*m_unk_108.begin();
    int number = (reinterpret_cast<int>(&*m_unk_108.end()) - reinterpret_cast<int>(items)) >> 2;
    for (i = 0; i < number; i = i + 1) {
        if (items[i] > value) {
            return i - 1;
        }
    }
    return number - 1;
}
