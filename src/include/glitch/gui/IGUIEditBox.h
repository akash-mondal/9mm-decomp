#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/video/SColor.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUIEditBox : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUIEditBox(); // slot +0x00 0x2fe7b8
    virtual void setOverrideFont(glitch::gui::IGUIFont * = 0) = 0; // slot +0x7C
    virtual void setOverrideColor(glitch::video::SColor) = 0; // slot +0x80
    virtual void enableOverrideColor(bool) = 0; // slot +0x84
    virtual void setDrawBorder(bool) = 0; // slot +0x88
    virtual void setTextAlignment(glitch::gui::EGUI_ALIGNMENT, glitch::gui::EGUI_ALIGNMENT) = 0; // slot +0x8C
    virtual void setWordWrap(bool) = 0; // slot +0x90
    virtual bool isWordWrapEnabled() const = 0; // slot +0x94
    virtual void setMultiLine(bool) = 0; // slot +0x98
    virtual bool isMultiLineEnabled() const = 0; // slot +0x9C
    virtual void setAutoScroll(bool) = 0; // slot +0xA0
    virtual bool isAutoScrollEnabled() const = 0; // slot +0xA4
    virtual void setPasswordBox(bool, wchar_t = L'*') = 0; // slot +0xA8
    virtual bool isPasswordBox() const = 0; // slot +0xAC
    virtual glitch::core::dimension2d<int> getTextDimension() = 0; // slot +0xB0
    virtual void setMax(unsigned int) = 0; // slot +0xB4
    virtual unsigned int getMax() const = 0; // slot +0xB8

    HEADER_INLINE IGUIEditBox(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x2fe546
};
}}
SIZE_IS(glitch::gui::IGUIEditBox, 0xC8); // estimated
