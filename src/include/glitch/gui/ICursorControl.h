#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/rect.h"

namespace glitch { namespace gui {
// size about 0x38 (never allocated alone)
struct ICursorControl : glitch::IReferenceCounted {
    HEADER_INLINE virtual ~ICursorControl() HEADER_EMPTY_BODY // slot +0x00 0x39a8da
    virtual void setVisible(bool) = 0; // slot +0x0C
    virtual bool isVisible() const = 0; // slot +0x10
    virtual void setPosition(const glitch::core::position2d<float> &) = 0; // slot +0x14
    virtual void setPosition(float, float) = 0; // slot +0x18
    virtual void setPosition(const glitch::core::position2d<int> &) = 0; // slot +0x1C
    virtual void setPosition(int, int) = 0; // slot +0x20
    virtual glitch::core::position2d<int> getPosition() = 0; // slot +0x24
    virtual glitch::core::position2d<float> getRelativePosition() = 0; // slot +0x28
    virtual void setReferenceRect(glitch::core::recti * = 0) = 0; // slot +0x2C
};
}}
SIZE_IS(glitch::gui::ICursorControl, 0x8); // estimated
