#include "glitch/gui/CGUIListBox.h"
#include "glitch/gui/IGUIElement.h"
#include "functions.h"
#include "globals.h"

void glitch::gui::CGUIListBox::updateAbsolutePosition()
{
    glitch::gui::IGUIElement::updateAbsolutePosition();
    recalculateItemHeight();
}

int glitch::gui::CGUIListBox::getSelected() const
{
    return m_selected;
}

unsigned int glitch::gui::CGUIListBox::addItem(const wchar_t *text)
{
    return addItem(text, -1);
}

unsigned int glitch::gui::CGUIListBox::getItemCount() const
{
    return ((reinterpret_cast<int>(&*m_unk_BC.end()) - reinterpret_cast<int>(&*m_unk_BC.begin())) >> 2) * -0x49249249;
}
