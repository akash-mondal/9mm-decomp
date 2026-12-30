#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIFont.h"

namespace glitch { namespace gui {
// size about 0x8 (never allocated alone)
struct IGUIFontBitmap : glitch::gui::IGUIFont {
    HEADER_INLINE virtual ~IGUIFontBitmap() HEADER_EMPTY_BODY // 0x306774
    virtual glitch::gui::IGUISpriteBank *getSpriteBank() const = 0; // slot +0x48
    virtual unsigned int getSpriteNoFromChar(const wchar_t *) const = 0; // slot +0x4C
};
}}
SIZE_IS(glitch::gui::IGUIFontBitmap, 0x8); // estimated
