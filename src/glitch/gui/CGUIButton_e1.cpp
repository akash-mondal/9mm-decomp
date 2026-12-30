#include "glitch/gui/CGUIButton.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/os/Timer.h"

bool glitch::gui::CGUIButton::isAlphaChannelUsed() const
{
    return m_unk_BE;
}

void glitch::gui::CGUIButton::setUseAlphaChannel(bool value)
{
    m_unk_BE = value;
}

void glitch::gui::CGUIButton::setDrawBorder(bool value)
{
    m_unk_BF = value;
}

bool glitch::gui::CGUIButton::isDrawingBorder() const
{
    return m_unk_BF;
}

bool glitch::gui::CGUIButton::isPushButton() const
{
    return m_unk_BD;
}

bool glitch::gui::CGUIButton::isPressed() const
{
    return m_unk_BC;
}

void glitch::gui::CGUIButton::setIsPushButton(bool value)
{
    m_unk_BD = value;
}

void glitch::gui::CGUIButton::setSpriteBank(glitch::gui::IGUISpriteBank *value)
{
    if (value) {
        value->m_refCounter = value->m_refCounter + 1;
    }
    if (m_iguiSpriteBank) {
        m_iguiSpriteBank->drop();
    }
    m_iguiSpriteBank = value;
}

void glitch::gui::CGUIButton::setOverrideFont(glitch::gui::IGUIFont *value)
{
    if (m_iguiFont) {
        m_iguiFont->drop();
    }
    m_iguiFont = value;
    if (value) {
        value->m_refCounter = value->m_refCounter + 1;
    }
}

void glitch::gui::CGUIButton::setPressed(bool value)
{
    if (m_unk_BC != value) {
        m_unk_C0 = glitch::os::Timer::getTime();
        m_unk_BC = value;
    }
}
