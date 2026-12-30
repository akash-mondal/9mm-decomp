#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIColorSelectDialog : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIColorSelectDialog(); // slot +0x00 0x2f746e

    HEADER_INLINE IGUIColorSelectDialog(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x2f7170
};
}}
SIZE_IS(glitch::gui::IGUIColorSelectDialog, 0xC8); // estimated
