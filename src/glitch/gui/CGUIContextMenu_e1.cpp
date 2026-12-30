#include "glitch/gui/CGUIContextMenu.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::gui::CGUIContextMenu::getItemCount() const
{
    return ((reinterpret_cast<int>(&*m_unk_C0.end()) - reinterpret_cast<int>(&*m_unk_C0.begin())) >> 2) * -0x49249249;
}
