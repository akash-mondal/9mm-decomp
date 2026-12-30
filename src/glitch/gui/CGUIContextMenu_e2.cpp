#include "glitch/gui/CGUIContextMenu.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::gui::CGUIContextMenu::getItemText(unsigned int value) const
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        return reinterpret_cast<int *>(a_item[value].m_unk_0);
    }
    return 0;
}

bool glitch::gui::CGUIContextMenu::isItemEnabled(unsigned int value) const
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        return a_item[value].m_unk_5[0];
    }
    return 0;
}
