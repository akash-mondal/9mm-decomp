#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIStaticText : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIStaticText(); // slot +0x00 0x312e96
    virtual void setOverrideFont(glitch::gui::IGUIFont * = 0) = 0; // slot +0x7C
    virtual glitch::gui::IGUIFont *getOverrideFont() const = 0; // slot +0x80
    virtual void setOverrideColor(glitch::video::SColor) = 0; // slot +0x84
    virtual const glitch::video::SColor &getOverrideColor() const = 0; // slot +0x88
    virtual void enableOverrideColor(bool) = 0; // slot +0x8C
    virtual bool isOverrideColorEnabled() const = 0; // slot +0x90
    virtual void setBackgroundColor(glitch::video::SColor) = 0; // slot +0x94
    virtual void setDrawBackground(bool) = 0; // slot +0x98
    virtual void setDrawBorder(bool) = 0; // slot +0x9C
    virtual void setTextAlignment(glitch::gui::EGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT) = 0; // slot +0xA0
    virtual void setWordWrap(bool) = 0; // slot +0xA4
    virtual bool isWordWrapEnabled() const = 0; // slot +0xA8
    virtual int getTextHeight() const = 0; // slot +0xAC
    virtual int getTextWidth() const = 0; // slot +0xB0

    HEADER_INLINE IGUIStaticText(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x312d06
};
}}
SIZE_IS(glitch::gui::IGUIStaticText, 0xC8); // estimated
