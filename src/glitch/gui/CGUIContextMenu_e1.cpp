#include "glitch/gui/CGUIContextMenu.h"
#include "functions.h"
#include "globals.h"

void glitch::gui::CGUIContextMenu::setItemChecked(unsigned int value, bool enabled)
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        a_item[value].m_checked = enabled;
    }
}

void glitch::gui::CGUIContextMenu::setItemEnabled(unsigned int value, bool enabled)
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        a_item[value].m_unk_5 = enabled;
    }
}

bool glitch::gui::CGUIContextMenu::isItemChecked(unsigned int value) const
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        return a_item[value].m_checked;
    }
    return 0;
}
