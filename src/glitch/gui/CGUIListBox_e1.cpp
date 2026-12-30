#include "glitch/gui/CGUIListBox.h"
#include "glitch/gui/IGUIElement.h"
#include "functions.h"
#include "globals.h"
#include "glitch/os/Timer.h"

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

bool glitch::gui::CGUIListBox::isAutoScrollEnabled() const
{
    return m_isAutoScrollEnabled;
}

void glitch::gui::CGUIListBox::setAutoScrollEnabled(bool value)
{
    m_isAutoScrollEnabled = value;
}

void glitch::gui::CGUIListBox::setSelected(int value)
{
    int number = -1;
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>(((reinterpret_cast<int>(&*m_unk_BC.end()) - reinterpret_cast<int>(&*m_unk_BC.begin())) >> 2) * -0x49249249)) {
        number = value;
    }
    m_selected = number;
    m_unk_E8 = glitch::os::Timer::getTime();
    recalculateScrollPos();
}
