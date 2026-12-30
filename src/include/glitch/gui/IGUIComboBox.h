#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIComboBox : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIComboBox(); // slot +0x00 0x2f87aa
    virtual unsigned int getItemCount() const = 0; // slot +0x7C
    virtual const wchar_t *getItem(unsigned int) const = 0; // slot +0x80
    virtual unsigned int addItem(const wchar_t *) = 0; // slot +0x84
    virtual void removeItem(unsigned int) = 0; // slot +0x88
    virtual void clear() = 0; // slot +0x8C
    virtual int getSelected() const = 0; // slot +0x90
    virtual void setSelected(int) = 0; // slot +0x94
    virtual void setTextAlignment(glitch::gui::EGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT) = 0; // slot +0x98

    HEADER_INLINE IGUIComboBox(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x2f862c
};
}}
SIZE_IS(glitch::gui::IGUIComboBox, 0xC8); // estimated
