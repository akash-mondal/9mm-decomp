#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIListBox : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIListBox(); // slot +0x00 0x30a4ae
    virtual unsigned int getItemCount() const = 0; // slot +0x7C
    virtual const wchar_t *getListItem(unsigned int) const = 0; // slot +0x80
    virtual unsigned int addItem(const wchar_t *) = 0; // slot +0x84
    virtual unsigned int addItem(const wchar_t *, int) = 0; // slot +0x88
    virtual void removeItem(unsigned int) = 0; // slot +0x8C
    virtual int getIcon(unsigned int) const = 0; // slot +0x90
    virtual void setSpriteBank(glitch::gui::IGUISpriteBank *) = 0; // slot +0x94
    virtual void clear() = 0; // slot +0x98
    virtual int getSelected() const = 0; // slot +0x9C
    virtual void setSelected(int) = 0; // slot +0xA0
    virtual void setAutoScrollEnabled(bool) = 0; // slot +0xA4
    virtual bool isAutoScrollEnabled() const = 0; // slot +0xA8
    virtual void setItemOverrideColor(unsigned int, const glitch::video::SColor &) = 0; // slot +0xAC
    virtual void setItemOverrideColor(unsigned int, glitch::gui::EGUI_LISTBOX_COLOR, const glitch::video::SColor &) = 0; // slot +0xB0
    virtual void clearItemOverrideColor(unsigned int) = 0; // slot +0xB4
    virtual void clearItemOverrideColor(unsigned int, glitch::gui::EGUI_LISTBOX_COLOR) = 0; // slot +0xB8
    virtual bool hasItemOverrideColor(unsigned int, glitch::gui::EGUI_LISTBOX_COLOR) const = 0; // slot +0xBC
    virtual glitch::video::SColor getItemOverrideColor(unsigned int, glitch::gui::EGUI_LISTBOX_COLOR) const = 0; // slot +0xC0
    virtual glitch::video::SColor getItemDefaultColor(glitch::gui::EGUI_LISTBOX_COLOR) const = 0; // slot +0xC4
    virtual void setItem(unsigned int, const wchar_t *, int) = 0; // slot +0xC8
    virtual int insertItem(unsigned int, const wchar_t *, int) = 0; // slot +0xCC
    virtual void swapItems(unsigned int, unsigned int) = 0; // slot +0xD0

    HEADER_INLINE IGUIListBox(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x30a158
};
}}
SIZE_IS(glitch::gui::IGUIListBox, 0xC8); // estimated
