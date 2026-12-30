#include "glitch/gui/CGUISkin.h"
#include "glitch/gui/CGUISpriteBank.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include "glitch/gui/IGUISpriteBank.h"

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

glitch::gui::EGUI_SKIN_TYPE glitch::gui::CGUISkin::getType() const
{
    return static_cast<glitch::gui::EGUI_SKIN_TYPE>(m_type);
}

wchar_t *glitch::gui::CGUISkin::getDefaultText(glitch::gui::EGUI_DEFAULT_TEXT eGUI_DEFAULT_TEXT) const
{
    if (static_cast<unsigned int>(eGUI_DEFAULT_TEXT) <= 7) {
        return reinterpret_cast<int *>(m_unk_DC[eGUI_DEFAULT_TEXT + 6]);
    }
    return const_cast<wchar_t *>(m_unk_F4.c_str());
}

void glitch::gui::CGUISkin::setIcon(glitch::gui::EGUI_DEFAULT_ICON eGUI_DEFAULT_ICON, unsigned int value)
{
    if (static_cast<unsigned int>(eGUI_DEFAULT_ICON) <= 0x16) {
        m_unk_80[eGUI_DEFAULT_ICON] = value;
    }
}

unsigned int glitch::gui::CGUISkin::getIcon(glitch::gui::EGUI_DEFAULT_ICON eGUI_DEFAULT_ICON) const
{
    if (static_cast<unsigned int>(eGUI_DEFAULT_ICON) <= 0x16) {
        return m_unk_80[eGUI_DEFAULT_ICON];
    }
    return 0;
}

int glitch::gui::CGUISkin::getSize(glitch::gui::EGUI_DEFAULT_SIZE eGUI_DEFAULT_SIZE) const
{
    if (static_cast<unsigned int>(eGUI_DEFAULT_SIZE) <= 9) {
        return m_unk_58[eGUI_DEFAULT_SIZE];
    }
    return 0;
}

void glitch::gui::CGUISkin::setSpriteBank(glitch::gui::IGUISpriteBank *value)
{
    if (m_unk_DC[5]) {
        m_unk_DC[5]->drop();
    }
    if (value) {
        value->m_refCounter = value->m_refCounter + 1;
    }
    m_unk_DC[5] = value;
}

void glitch::gui::CGUISkin::draw2DRectangle(glitch::gui::IGUIElement *guiElement, const glitch::video::SColor &color, const glitch::core::recti &recti2, const glitch::core::recti *recti3)
{
    glitch::video::C2DDriver::draw2DRectangle(static_cast<const glitch::video::IVideoDriver *>(m_unk_114), *reinterpret_cast<const glitch::video::SColor *>(color.c), recti2, recti3);
}

void glitch::gui::CGUISkin::setFont(glitch::gui::IGUIFont *guiFont, glitch::gui::EGUI_DEFAULT_FONT eGUI_DEFAULT_FONT)
{
    if (static_cast<unsigned int>(eGUI_DEFAULT_FONT) <= 9) {
        if (m_unk_DC[eGUI_DEFAULT_FONT]) {
            m_unk_DC[eGUI_DEFAULT_FONT]->drop();
        }
        m_unk_DC[eGUI_DEFAULT_FONT] = guiFont;
        if (guiFont) {
            guiFont->m_refCounter = guiFont->m_refCounter + 1;
        }
    }
}
