#include "glitch/gui/CGUIFont.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUISpriteBank.h"

int glitch::gui::CGUIFont::getKerningHeight() const
{
    return m_kerningHeight;
}

glitch::gui::IGUISpriteBank *glitch::gui::CGUIFont::getSpriteBank() const
{
    return static_cast<glitch::gui::IGUISpriteBank *>(m_spriteBank);
}

void glitch::gui::CGUIFont::setKerningHeight(int value)
{
    m_kerningHeight = value;
}

void glitch::gui::CGUIFont::setKerningWidth(int value)
{
    m_kerningWidth = value;
}
