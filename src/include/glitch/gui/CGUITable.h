#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUITable.h"

namespace glitch { namespace gui {
// size 0x124
struct CGUITable : glitch::gui::IGUITable {
    struct Cell;
    struct Column;
    struct Row;
    // size about 0x10 (never allocated alone)
    struct Cell {
        FORCE_INLINE Cell() : m_unk_C(0) {}
        HEADER_IMPLICIT(HEADER_INLINE Cell(const glitch::gui::CGUITable::Cell &);) // 0x318c58
        HEADER_IMPLICIT(HEADER_INLINE ~Cell();) // 0x318de0
        HEADER_IMPLICIT(HEADER_INLINE glitch::gui::CGUITable::Cell &operator=(const glitch::gui::CGUITable::Cell &);) // 0x318abe

        glitch::core::stringw m_unk_0; // +0x0
        glitch::core::stringw m_unk_4; // +0x4
        glitch::video::SColor m_unk_8; // +0x8
        void *m_unk_C; // +0xC
    };
    // size about 0x10 (never allocated alone)
    struct Column {
        FORCE_INLINE Column() : m_unk_8(0), m_unk_C(glitch::gui::EGUICO_NONE) {}

        glitch::core::stringw m_unk_0; // +0x0
        glitch::video::SColor m_unk_4; // +0x4
        unsigned int m_unk_8; // +0x8
        glitch::gui::EGUI_COLUMN_ORDERING m_unk_C; // +0xC
    };
    // size not seen
    struct Row {
        std::vector<glitch::gui::CGUITable::Cell, glitch::core::SAllocator<glitch::gui::CGUITable::Cell> > Items;
    };
    virtual ~CGUITable(); // slot +0x00 0x3180a4
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x316b50
    virtual void draw(); // slot +0x20 0x315fe4
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x74 0x316fac
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x78 0x31833e
    virtual void addColumn(const wchar_t *, int = -1); // slot +0x7C 0x31815a
    virtual void removeColumn(unsigned int); // slot +0x80 0x317924
    virtual int getColumnCount() const; // slot +0x84 0x315f2c
    virtual bool setActiveColumn(int, bool = false); // slot +0x88 0x315de0
    virtual int getActiveColumn() const; // slot +0x8C 0x3152ea
    virtual glitch::gui::EGUI_ORDERING_MODE getActiveColumnOrdering() const; // slot +0x90 0x3152f8
    virtual void setColumnWidth(unsigned int, unsigned int); // slot +0x94 0x317860
    virtual void setResizableColumns(bool); // slot +0x98 0x315306
    virtual bool hasResizableColumns() const; // slot +0x9C 0x315318
    virtual void setColumnOrdering(unsigned int, glitch::gui::EGUI_COLUMN_ORDERING); // slot +0xA0 0x315cfa
    virtual int getSelected() const; // slot +0xA4 0x315328
    virtual int getSelectedColumn() const; // slot +0xA8 0x315336
    virtual int getRowCount() const; // slot +0xAC 0x3158cc
    virtual void addRow(unsigned int); // slot +0xB0 0x317eb0
    virtual void removeRow(unsigned int); // slot +0xB4 0x317aa2
    virtual void clearRows(); // slot +0xB8 0x317e4c
    virtual void swapRows(unsigned int, unsigned int); // slot +0xBC 0x317d94
    virtual void orderRows(int = -1, glitch::gui::EGUI_ORDERING_MODE = EGUIOM_ASCENDING); // slot +0xC0 0x317b1a
    virtual void getRowColumn(unsigned int, unsigned int, int &, int &); // slot +0xC4 0x315bee
    virtual void setCellText(unsigned int, unsigned int, const wchar_t *); // slot +0xC8 0x317794
    virtual void setCellText(unsigned int, unsigned int, const wchar_t *, glitch::video::SColor); // slot +0xCC 0x3176ec
    virtual void setCellData(unsigned int, unsigned int, void *); // slot +0xD0 0x315d24
    virtual void setCellColor(unsigned int, unsigned int, glitch::video::SColor); // slot +0xD4 0x315d82
    virtual const wchar_t *getCellText(unsigned int, unsigned int) const; // slot +0xD8 0x315f94
    virtual void *getCellData(unsigned int, unsigned int) const; // slot +0xDC 0x315f44
    virtual void clear(); // slot +0xE0 0x3179d6
    virtual void setDrawFlags(int); // slot +0xE4 0x3158ac
    virtual int getDrawFlags() const; // slot +0xE8 0x3158be
    virtual void setSelectableColumn(bool); // slot +0xEC 0x315344
    virtual bool getSelectableColumn(); // slot +0xF0 0x315356
    virtual void refreshControls(); // slot +0xF4 0x31548a
    virtual void checkScrollbars(); // slot +0xF8 0x3158ea

    CGUITable(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti, bool = true, bool = false, bool = true); // 0x3168a2
    void recalculateWidths(); // 0x315366
    void recalculateHeights(); // 0x3153b2
    bool dragColumnStart(int, int); // 0x3154e6
    bool dragColumnUpdate(int); // 0x3155a6
    bool selectColumnHeader(int, int); // 0x315626
    void selectNew(int, bool = false); // 0x3156d4
    void selectColumn(int, bool); // 0x3157d4
    void breakText(const glitch::core::stringw &, glitch::core::stringw &, unsigned int); // 0x31751a

    std::vector<glitch::gui::CGUITable::Column, glitch::core::SAllocator<glitch::gui::CGUITable::Column> > m_unk_BC; // +0xBC
    std::vector<glitch::gui::CGUITable::Row, glitch::core::SAllocator<glitch::gui::CGUITable::Row> > m_unk_C8; // +0xC8
    glitch::gui::IGUIFont *m_referenceCounted; // +0xD4
    glitch::gui::IGUIScrollBar *m_unk_D8; // +0xD8
    glitch::gui::IGUIScrollBar *m_unk_DC; // +0xDC
    bool m_clip; // +0xE0
    bool m_drawBack; // +0xE1
    bool m_moveOverSelect; // +0xE2
    bool m_unk_E3; // +0xE3
    int m_unk_E4; // +0xE4
    int m_unk_E8; // +0xE8
    bool m_resizableColumns; // +0xEC
    bool m_selectableColumn; // +0xED
    int m_unk_F0; // +0xF0
    int m_unk_F4; // +0xF4
    int m_unk_F8; // +0xF8
    int m_selected; // +0xFC
    int m_selectedColumn; // +0x100
    int m_cellHeightPadding; // +0x104
    int m_cellWidthPadding; // +0x108
    int m_activeColumn; // +0x10C
    glitch::gui::EGUI_ORDERING_MODE m_activeColumnOrdering; // +0x110
    int m_drawFlags; // +0x114
};
}}
SIZE_IS(glitch::gui::CGUITable, 0x124);
AT(glitch::gui::CGUITable, m_resizableColumns, 0xEC);
AT(glitch::gui::CGUITable, m_drawFlags, 0x114);
SIZE_IS(glitch::gui::CGUITable::Cell, 0x10); // estimated
AT(glitch::gui::CGUITable::Cell, m_unk_0, 0x0);
AT(glitch::gui::CGUITable::Cell, m_unk_C, 0xC);
SIZE_IS(glitch::gui::CGUITable::Column, 0x10); // estimated
AT(glitch::gui::CGUITable::Column, m_unk_0, 0x0);
AT(glitch::gui::CGUITable::Column, m_unk_C, 0xC);
