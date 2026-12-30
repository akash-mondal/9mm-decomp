#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUITable : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUITable(); // slot +0x00 0x3195ee
    virtual void addColumn(const wchar_t *, int = -1) = 0; // slot +0x7C
    virtual void removeColumn(unsigned int) = 0; // slot +0x80
    virtual int getColumnCount() const = 0; // slot +0x84
    virtual bool setActiveColumn(int, bool = false) = 0; // slot +0x88
    virtual int getActiveColumn() const = 0; // slot +0x8C
    virtual glitch::gui::EGUI_ORDERING_MODE getActiveColumnOrdering() const = 0; // slot +0x90
    virtual void setColumnWidth(unsigned int, unsigned int) = 0; // slot +0x94
    virtual void setResizableColumns(bool) = 0; // slot +0x98
    virtual bool hasResizableColumns() const = 0; // slot +0x9C
    virtual void setColumnOrdering(unsigned int, glitch::gui::EGUI_COLUMN_ORDERING) = 0; // slot +0xA0
    virtual int getSelected() const = 0; // slot +0xA4
    virtual int getSelectedColumn() const = 0; // slot +0xA8
    virtual int getRowCount() const = 0; // slot +0xAC
    virtual void addRow(unsigned int) = 0; // slot +0xB0
    virtual void removeRow(unsigned int) = 0; // slot +0xB4
    virtual void clearRows() = 0; // slot +0xB8
    virtual void swapRows(unsigned int, unsigned int) = 0; // slot +0xBC
    virtual void orderRows(int = -1, glitch::gui::EGUI_ORDERING_MODE = EGUIOM_ASCENDING) = 0; // slot +0xC0
    virtual void getRowColumn(unsigned int, unsigned int, int &, int &) = 0; // slot +0xC4
    virtual void setCellText(unsigned int, unsigned int, const wchar_t *) = 0; // slot +0xC8
    virtual void setCellText(unsigned int, unsigned int, const wchar_t *, glitch::video::SColor) = 0; // slot +0xCC
    virtual void setCellData(unsigned int, unsigned int, void *) = 0; // slot +0xD0
    virtual void setCellColor(unsigned int, unsigned int, glitch::video::SColor) = 0; // slot +0xD4
    virtual const wchar_t *getCellText(unsigned int, unsigned int) const = 0; // slot +0xD8
    virtual void *getCellData(unsigned int, unsigned int) const = 0; // slot +0xDC
    virtual void clear() = 0; // slot +0xE0
    virtual void setDrawFlags(int) = 0; // slot +0xE4
    virtual int getDrawFlags() const = 0; // slot +0xE8
    virtual void setSelectableColumn(bool) = 0; // slot +0xEC
    virtual bool getSelectableColumn() = 0; // slot +0xF0

    HEADER_INLINE IGUITable(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x3189aa
};
}}
SIZE_IS(glitch::gui::IGUITable, 0xC8); // estimated
