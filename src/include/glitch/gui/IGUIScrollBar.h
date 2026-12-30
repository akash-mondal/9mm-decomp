#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIScrollBar : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIScrollBar(); // slot +0x00 0x30e590
    virtual int getMax() const = 0; // slot +0x7C
    virtual void setMax(int) = 0; // slot +0x80
    virtual int getSmallStep() const = 0; // slot +0x84
    virtual void setSmallStep(int) = 0; // slot +0x88
    virtual int getLargeStep() const = 0; // slot +0x8C
    virtual void setLargeStep(int) = 0; // slot +0x90
    virtual int getPos() const = 0; // slot +0x94
    virtual void setPos(int) = 0; // slot +0x98

    HEADER_INLINE IGUIScrollBar(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x30e412
};
}}
SIZE_IS(glitch::gui::IGUIScrollBar, 0xC8); // estimated
