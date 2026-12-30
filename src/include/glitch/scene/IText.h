#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x4 (never allocated alone)
struct IText {
    HEADER_INLINE virtual ~IText() HEADER_EMPTY_BODY // slot +0x00 0x3635a8
    virtual void setText(const wchar_t *) = 0; // slot +0x08
    virtual void setTextColor(glitch::video::SColor) = 0; // slot +0x0C
};
}}
SIZE_IS(glitch::scene::IText, 0x4); // estimated
