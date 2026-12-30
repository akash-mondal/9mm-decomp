#include "glitch/gui/CGUITable.h"
#include "functions.h"
#include "globals.h"

int glitch::gui::CGUITable::getColumnCount() const
{
    return (reinterpret_cast<int>(&*m_unk_BC.end()) - reinterpret_cast<int>(&*m_unk_BC.begin())) >> 4;
}

int glitch::gui::CGUITable::getRowCount() const
{
    return ((reinterpret_cast<int>(&*m_unk_C8.end()) - reinterpret_cast<int>(&*m_unk_C8.begin())) >> 2) * -0x55555555;
}

int glitch::gui::CGUITable::getDrawFlags() const
{
    return m_drawFlags;
}

void glitch::gui::CGUITable::setDrawFlags(int value)
{
    m_drawFlags = value;
}
