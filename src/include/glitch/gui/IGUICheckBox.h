#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUICheckBox : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUICheckBox(); // slot +0x00 0x2f5abe
    virtual void setChecked(bool) = 0; // slot +0x7C
    virtual bool isChecked() const = 0; // slot +0x80

    HEADER_INLINE IGUICheckBox(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x2f5940
};
}}
SIZE_IS(glitch::gui::IGUICheckBox, 0xC8); // estimated
