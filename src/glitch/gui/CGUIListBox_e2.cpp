#include "glitch/gui/CGUIListBox.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "functions.h"
#include "globals.h"

void glitch::gui::CGUIListBox::setSpriteBank(glitch::gui::IGUISpriteBank *value)
{
    if (m_iguiSpriteBank) {
        m_iguiSpriteBank->drop();
    }
    m_iguiSpriteBank = value;
    if (value) {
        value->m_refCounter = value->m_refCounter + 1;
    }
}

const wchar_t *glitch::gui::CGUIListBox::getListItem(unsigned int value) const
{
    if (value >= m_unk_BC.size())
        return 0;
    return m_unk_BC[value].m_unk_0.c_str();
}
