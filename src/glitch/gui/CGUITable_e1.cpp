#include "glitch/gui/CGUITable.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/CGUIScrollBar.h"

int glitch::gui::CGUITable::getSelectedColumn() const
{
    return m_selectedColumn;
}

void glitch::gui::CGUITable::setSelectableColumn(bool value)
{
    m_selectableColumn = value;
}

bool glitch::gui::CGUITable::getSelectableColumn()
{
    return m_selectableColumn;
}
