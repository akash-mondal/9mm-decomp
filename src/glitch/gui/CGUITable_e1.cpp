#include "glitch/gui/CGUITable.h"
#include "functions.h"
#include "globals.h"

bool glitch::gui::CGUITable::getSelectableColumn()
{
    return m_selectableColumn;
}

glitch::gui::EGUI_ALIGNMENT glitch::gui::CGUITable::getActiveColumnOrdering() const
{
    return static_cast<glitch::gui::EGUI_ALIGNMENT>(m_activeColumnOrdering);
}

void glitch::gui::CGUITable::setResizableColumns(bool value)
{
    m_resizableColumns = value;
}

void glitch::gui::CGUITable::setSelectableColumn(bool value)
{
    m_selectableColumn = value;
}

int glitch::gui::CGUITable::getActiveColumn() const
{
    return m_activeColumn;
}
