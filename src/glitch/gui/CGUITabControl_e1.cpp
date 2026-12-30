#include "glitch/gui/CGUITabControl.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/CGUITab.h"
#include "glitch/gui/IGUITab.h"

int glitch::gui::CGUITabControl::getTabCount() const
{
    return (reinterpret_cast<int>(&*m_unk_BC.end()) - reinterpret_cast<int>(&*m_unk_BC.begin())) >> 2;
}

int glitch::gui::CGUITabControl::getActiveTab() const
{
    return m_activeTab;
}

void glitch::gui::CGUITabControl::setTabHeight(int value)
{
    int number = 0;
    if (0 <= value) {
        number = value;
    }
    m_tabHeight = number;
    m_unk_E0 = number * 2;
    recalculateScrollBar();
}

glitch::gui::EGUI_ALIGNMENT glitch::gui::CGUITabControl::getTabVerticalAlignment() const
{
    return static_cast<glitch::gui::EGUI_ALIGNMENT>(m_tabVerticalAlignment);
}

int glitch::gui::CGUITabControl::getTabExtraWidth() const
{
    return m_tabExtraWidth;
}

int glitch::gui::CGUITabControl::getTabHeight() const
{
    return m_tabHeight;
}

void glitch::gui::CGUITabControl::updateAbsolutePosition()
{
    glitch::gui::IGUIElement::updateAbsolutePosition();
    recalculateScrollBar();
}

void glitch::gui::CGUITabControl::setTabExtraWidth(int value)
{
    int number = 0;
    if (0 <= value) {
        number = value;
    }
    m_tabExtraWidth = number;
    recalculateScrollBar();
}

glitch::gui::IGUITab *glitch::gui::CGUITabControl::getTab(int value) const
{
    glitch::gui::CGUITab **guiTab = &*m_unk_BC.begin();
    if (static_cast<unsigned int>(value) < static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_BC.end()) - reinterpret_cast<int>(guiTab)) >> 2)) {
        return guiTab[value];
    }
    return 0;
}

void glitch::gui::CGUITabControl::scrollRight()
{
    int number = m_unk_E4;
    if (number < (((reinterpret_cast<int>(&*m_unk_BC.end()) - reinterpret_cast<int>(&*m_unk_BC.begin())) >> 2) - 1) && needScrollControl(number, 1)) {
        m_unk_E4 = m_unk_E4 + 1;
    }
    recalculateScrollBar();
}
