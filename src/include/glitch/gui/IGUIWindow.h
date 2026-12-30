#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIWindow : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIWindow(); // slot +0x00 0x31b31c
    virtual glitch::gui::IGUIButton *getCloseButton() const = 0; // slot +0x7C
    virtual glitch::gui::IGUIButton *getMinimizeButton() const = 0; // slot +0x80
    virtual glitch::gui::IGUIButton *getMaximizeButton() const = 0; // slot +0x84

    HEADER_INLINE IGUIWindow(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x31b19e
};
}}
SIZE_IS(glitch::gui::IGUIWindow, 0xC8); // estimated
