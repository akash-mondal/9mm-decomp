#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIListBox.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace gui {
// size 0x108
struct CGUIListBox : glitch::gui::IGUIListBox {
    struct ListItem;
    struct ListItemOverrideColor {
        glitch::video::SColor m_color;
        bool m_use;
    };
    // size about 0x1C (never allocated alone)
    struct ListItem {
        struct ListItemOverrideColor {
            ListItemOverrideColor() : Use(false) {}
            bool Use;
            glitch::video::SColor Color;
        };

        ListItem() : m_unk_4(-1) {}

        glitch::core::stringw m_unk_0; // +0x0
        int m_unk_4; // +0x4
        glitch::gui::CGUIListBox::ListItem::ListItemOverrideColor m_unk_8[4]; // +0x8
    };
    virtual ~CGUIListBox(); // slot +0x00 0x30a09c
    virtual bool onEvent(const glitch::SEvent &); // slot +0x08 0x3099b0
    virtual void updateAbsolutePosition(); // slot +0x0C 0x307d3e
    virtual void draw(); // slot +0x20 0x308682
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x74 0x309380
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x78 0x309696
    virtual unsigned int getItemCount() const; // slot +0x7C 0x3080f0
    virtual const wchar_t *getListItem(unsigned int) const; // slot +0x80 0x308144
    virtual unsigned int addItem(const wchar_t *); // slot +0x84 0x307bfe
    virtual unsigned int addItem(const wchar_t *, int); // slot +0x88 0x309086
    virtual void removeItem(unsigned int); // slot +0x8C 0x308f10
    virtual int getIcon(unsigned int) const; // slot +0x90 0x30810e
    virtual void setSpriteBank(glitch::gui::IGUISpriteBank *); // slot +0x94 0x3082d4
    virtual void clear(); // slot +0x98 0x309126
    virtual int getSelected() const; // slot +0x9C 0x307d30
    virtual void setSelected(int); // slot +0xA0 0x3080a6
    virtual void setAutoScrollEnabled(bool); // slot +0xA4 0x307e22
    virtual bool isAutoScrollEnabled() const; // slot +0xA8 0x307e34
    virtual void setItemOverrideColor(unsigned int, const glitch::video::SColor &); // slot +0xAC 0x308040
    virtual void setItemOverrideColor(unsigned int, glitch::gui::EGUI_LISTBOX_COLOR, const glitch::video::SColor &); // slot +0xB0 0x308274
    virtual void clearItemOverrideColor(unsigned int); // slot +0xB4 0x30800a
    virtual void clearItemOverrideColor(unsigned int, glitch::gui::EGUI_LISTBOX_COLOR); // slot +0xB8 0x308232
    virtual bool hasItemOverrideColor(unsigned int, glitch::gui::EGUI_LISTBOX_COLOR) const; // slot +0xBC 0x3081ec
    virtual glitch::video::SColor getItemOverrideColor(unsigned int, glitch::gui::EGUI_LISTBOX_COLOR) const; // slot +0xC0 0x308176
    virtual glitch::video::SColor getItemDefaultColor(glitch::gui::EGUI_LISTBOX_COLOR) const; // slot +0xC4 0x30830e
    virtual void setItem(unsigned int, const wchar_t *, int); // slot +0xC8 0x308e8c
    virtual int insertItem(unsigned int, const wchar_t *, int); // slot +0xCC 0x3092d6
    virtual void swapItems(unsigned int, unsigned int); // slot +0xD0 0x3091b4

    CGUIListBox(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti, bool = true, bool = false, bool = false); // 0x3083dc
    void recalculateItemHeight(); // 0x307c24
    void recalculateScrollPos(); // 0x307d5e
    void recalculateItemWidth(int); // 0x307e44
    void selectNew(int, bool = false); // 0x307f02
    bool getSerializationLabels(glitch::gui::EGUI_LISTBOX_COLOR, glitch::core::stringc &, glitch::core::stringc &) const; // 0x308de0

    std::vector<glitch::gui::CGUIListBox::ListItem, glitch::core::SAllocator<glitch::gui::CGUIListBox::ListItem> > m_unk_BC; // +0xBC
    int m_selected; // +0xC8
    int m_unk_CC; // +0xCC
    int m_unk_D0; // +0xD0
    int m_unk_D4; // +0xD4
    glitch::gui::IGUIFont *m_referenceCounted; // +0xD8
    glitch::gui::IGUISpriteBank *m_iguiSpriteBank; // +0xDC
    glitch::gui::IGUIScrollBar *m_cguiScrollBar; // +0xE0
    bool m_unk_E4; // +0xE4
    bool m_drawBack; // +0xE5
    bool m_moveOverSelect; // +0xE6
    unsigned int m_unk_E8; // +0xE8
    bool m_isAutoScrollEnabled; // +0xEC
    glitch::core::stringw m_unk_F0; // +0xF0
    unsigned int m_unk_F4; // +0xF4
    bool m_unk_F8; // +0xF8
};
}}
SIZE_IS(glitch::gui::CGUIListBox, 0x108);
AT(glitch::gui::CGUIListBox, m_cguiScrollBar, 0xE0);
AT(glitch::gui::CGUIListBox, m_unk_F8, 0xF8);
SIZE_IS(glitch::gui::CGUIListBox::ListItem, 0x1C); // estimated
AT(glitch::gui::CGUIListBox::ListItem, m_unk_0, 0x0);
