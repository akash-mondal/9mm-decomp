#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUITab : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUITab(); // slot +0x00 0x31517c
    virtual int getNumber() const = 0; // slot +0x7C
    virtual void setDrawBackground(bool = true) = 0; // slot +0x80
    virtual void setBackgroundColor(glitch::video::SColor) = 0; // slot +0x84
    virtual bool isDrawingBackground() const = 0; // slot +0x88
    virtual glitch::video::SColor getBackgroundColor() const = 0; // slot +0x8C
    virtual void setTextColor(glitch::video::SColor) = 0; // slot +0x90
    virtual glitch::video::SColor getTextColor() const = 0; // slot +0x94

    HEADER_INLINE IGUITab(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x314c64
};
}}
SIZE_IS(glitch::gui::IGUITab, 0xC8); // estimated
