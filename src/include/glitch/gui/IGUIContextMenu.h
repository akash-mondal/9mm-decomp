#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIContextMenu : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIContextMenu(); // slot +0x00 0x2faeac
    virtual unsigned int getItemCount() const = 0; // slot +0x7C
    virtual unsigned int addItem(const wchar_t *, int = -1, bool = true, bool = false, bool = false) = 0; // slot +0x80
    virtual void addSeparator() = 0; // slot +0x84
    virtual const wchar_t *getItemText(unsigned int) const = 0; // slot +0x88
    virtual void setItemText(unsigned int, const wchar_t *) = 0; // slot +0x8C
    virtual bool isItemEnabled(unsigned int) const = 0; // slot +0x90
    virtual void setItemEnabled(unsigned int, bool) = 0; // slot +0x94
    virtual void setItemChecked(unsigned int, bool) = 0; // slot +0x98
    virtual bool isItemChecked(unsigned int) const = 0; // slot +0x9C
    virtual void removeItem(unsigned int) = 0; // slot +0xA0
    virtual void removeAllItems() = 0; // slot +0xA4
    virtual int getSelectedItem() const = 0; // slot +0xA8
    virtual int getItemCommandId(unsigned int) const = 0; // slot +0xAC
    virtual void setItemCommandId(unsigned int, int) = 0; // slot +0xB0
    virtual glitch::gui::IGUIContextMenu *getSubMenu(unsigned int) const = 0; // slot +0xB4

    HEADER_INLINE IGUIContextMenu(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x2fa8ea
};
}}
SIZE_IS(glitch::gui::IGUIContextMenu, 0xC8); // estimated
