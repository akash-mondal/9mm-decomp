#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIFont.h"

namespace glitch { namespace gui {
// size about 0x8 (never allocated alone)
struct IGUIFontBitmap : glitch::gui::IGUIFont {
    HEADER_INLINE ~IGUIFontBitmap(); // 0x306774
};
}}
SIZE_IS(glitch::gui::IGUIFontBitmap, 0x8); // estimated
