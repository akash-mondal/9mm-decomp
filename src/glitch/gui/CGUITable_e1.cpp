#include "glitch/gui/CGUITable.h"
#include "functions.h"
#include "globals.h"
#include "glitch/gui/CGUIScrollBar.h"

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

int glitch::gui::CGUITable::getSelectedColumn() const
{
    return m_selectedColumn;
}

int glitch::gui::CGUITable::getSelected() const
{
    return m_selected;
}

bool glitch::gui::CGUITable::hasResizableColumns() const
{
    return m_resizableColumns;
}

void glitch::gui::CGUITable::refreshControls()
{
    updateAbsolutePosition();
    glitch::gui::CGUIScrollBar *guiScrollBar = m_unk_D8;
    if (guiScrollBar) {
        guiScrollBar->setVisible(0);
    }
    guiScrollBar = m_unk_DC;
    if (guiScrollBar) {
        guiScrollBar->setVisible(0);
    }
    recalculateHeights();
    recalculateWidths();
}
