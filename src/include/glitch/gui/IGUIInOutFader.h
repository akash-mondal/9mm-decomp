#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIInOutFader : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIInOutFader(); // slot +0x00 0x307a90
    virtual glitch::video::SColor getColor() const = 0; // slot +0x7C
    virtual void setColor(glitch::video::SColor) = 0; // slot +0x80
    virtual void setColor(glitch::video::SColor, glitch::video::SColor) = 0; // slot +0x84
    virtual void fadeIn(unsigned int) = 0; // slot +0x88
    virtual void fadeOut(unsigned int) = 0; // slot +0x8C
    virtual bool isReady() const = 0; // slot +0x90

    HEADER_INLINE IGUIInOutFader(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x307912
};
}}
SIZE_IS(glitch::gui::IGUIInOutFader, 0xC8); // estimated
