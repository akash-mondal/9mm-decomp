#include "glitch/gui/CGUIContextMenu.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::gui::CGUIContextMenu::getItemText(unsigned int value) const
{
    if (value >= m_unk_C0.size())
        return 0;
    return m_unk_C0[value].m_unk_0.c_str();
}

bool glitch::gui::CGUIContextMenu::isItemEnabled(unsigned int value) const
{
    if (value >= m_unk_C0.size())
        return false;
    return m_unk_C0[value].m_unk_5[0];
}
