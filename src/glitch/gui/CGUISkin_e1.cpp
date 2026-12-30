#include "glitch/gui/CGUISkin.h"
#include "glitch/gui/CGUISpriteBank.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUIFont.h"

glitch::gui::CGUISpriteBank *glitch::gui::CGUISkin::getSpriteBank() const
{
    return static_cast<glitch::gui::CGUISpriteBank *>(m_unk_DC[5]);
}

void glitch::gui::CGUISkin::setSize(glitch::gui::EGUI_DEFAULT_SIZE eGUI_DEFAULT_SIZE, int value)
{
    if (static_cast<unsigned int>(eGUI_DEFAULT_SIZE) <= 9) {
        m_unk_58[eGUI_DEFAULT_SIZE] = value;
    }
}

glitch::gui::IGUIFont *glitch::gui::CGUISkin::getFont(glitch::gui::EGUI_DEFAULT_FONT eGUI_DEFAULT_FONT) const
{
    if (static_cast<unsigned int>(eGUI_DEFAULT_FONT) >= 10 || !static_cast<glitch::gui::IGUIFont *>(m_unk_DC[eGUI_DEFAULT_FONT])) {
        return static_cast<glitch::gui::IGUIFont *>(m_unk_DC[0]);
    }
    return static_cast<glitch::gui::IGUIFont *>(m_unk_DC[eGUI_DEFAULT_FONT]);
}
