#include "glitch/gui/CGUIContextMenu.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::gui::CGUIContextMenu::getItemCount() const
{
    return ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(&*m_unk_C0.begin())) >> 2) * -0x49249249;
}

int glitch::gui::CGUIContextMenu::getSelectedItem() const
{
    return m_unk_BC;
}

bool glitch::gui::CGUIContextMenu::isItemChecked(unsigned int value) const
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        return a_item[value].m_unk_5[1];
    }
    return 0;
}

void glitch::gui::CGUIContextMenu::setItemEnabled(unsigned int value, bool enabled)
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        a_item[value].m_unk_5[0] = enabled;
    }
}

void glitch::gui::CGUIContextMenu::setItemChecked(unsigned int value, bool enabled)
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        a_item[value].m_unk_5[1] = enabled;
    }
}

glitch::gui::CGUIContextMenu *glitch::gui::CGUIContextMenu::getSubMenu(unsigned int value) const
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        return a_item[value].m_cguiContextMenu;
    }
    return 0;
}

int glitch::gui::CGUIContextMenu::getItemCommandId(unsigned int value) const
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        return a_item[value].m_unk_18;
    }
    return -1;
}

void glitch::gui::CGUIContextMenu::setItemCommandId(unsigned int value, int value2)
{
    glitch::gui::CGUIContextMenu::SItem *a_item = &*m_unk_C0.begin();
    unsigned int number = ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(a_item)) >> 2) * -0x49249249;
    if (number >= value && number - value) {
        a_item[value].m_unk_18 = value2;
    }
}

void glitch::gui::CGUIContextMenu::addSeparator()
{
    addItem(0, -1, 1, 0, 0);
}
