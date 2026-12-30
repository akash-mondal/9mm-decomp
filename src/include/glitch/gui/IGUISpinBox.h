#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/gui/IGUIElement.h"

namespace glitch { namespace gui {
// size about 0xC8 (never allocated alone)
struct IGUISpinBox : glitch::gui::IGUIElement {
    HEADER_INLINE virtual ~IGUISpinBox(); // slot +0x00 0x3114dc
    virtual glitch::gui::IGUIEditBox *getEditBox() const = 0; // slot +0x7C
    virtual void setValue(float) = 0; // slot +0x80
    virtual float getValue() const = 0; // slot +0x84
    virtual void setRange(float, float) = 0; // slot +0x88
    virtual float getMin() const = 0; // slot +0x8C
    virtual float getMax() const = 0; // slot +0x90
    virtual void setStepSize(float = 1.f) = 0; // slot +0x94
    virtual void setDecimalPlaces(int) = 0; // slot +0x98
    virtual float getStepSize() const = 0; // slot +0x9C

    HEADER_INLINE IGUISpinBox(glitch::gui::IGUIEnvironment *, glitch::gui::IGUIElement *, int, glitch::core::recti); // 0x31135e
};
}}
SIZE_IS(glitch::gui::IGUISpinBox, 0xC8); // estimated
