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
    glitch::gui::CGUIListBox::ListItem *listItem = &*m_unk_BC.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_BC.end()) - reinterpret_cast<int>(listItem)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        return *reinterpret_cast<int **>(value * 0x1c + reinterpret_cast<int>(listItem));
    }
    return 0;
}
