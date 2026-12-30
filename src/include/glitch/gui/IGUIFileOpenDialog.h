#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIFileOpenDialog : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIFileOpenDialog(); // slot +0x00 0x304be8
    virtual const wchar_t *getFileName() const = 0; // slot +0x7C

    HEADER_INLINE IGUIFileOpenDialog(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x304a6a
};
}}
SIZE_IS(glitch::gui::IGUIFileOpenDialog, 0xC8); // estimated
