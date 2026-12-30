#include "glitch/gui/CGUITabControl.h"
#include "functions.h"
#include "globals.h"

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
