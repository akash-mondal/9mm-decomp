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

int glitch::gui::CGUIFont::getCharacterFromPos(const wchar_t *text, int value) const
{
    int number, v3 = 0, v4;
    for (v4 = 0; number = text[v4], number; v4++) {
        glitch::gui::CGUIFont::SFontArea *fontArea = reinterpret_cast<glitch::gui::CGUIFont::SFontArea *>(getAreaFromCharacter(static_cast<wchar_t>(number)) * 0x10 + reinterpret_cast<int>(&*m_unk_8.begin()));
        v3 += (fontArea->m_unk_8 + fontArea->m_unk_4) + fontArea->m_unk_0;
        if (value <= v3) return v4;
    }
    return -1;
}
