#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x4 (never allocated alone)
struct IBillboard {
    HEADER_INLINE virtual ~IBillboard() HEADER_EMPTY_BODY // slot +0x00 0x33bb58
    virtual void setSize(const glitch::core::dimension2df &) = 0; // slot +0x08
    virtual const glitch::core::dimension2df &getSize() const = 0; // slot +0x0C
    virtual void setColor(const glitch::video::SColor &) = 0; // slot +0x10
    virtual void setColor(const glitch::video::SColor &, const glitch::video::SColor &) = 0; // slot +0x14
    virtual void getColor(glitch::video::SColor &, glitch::video::SColor &) const = 0; // slot +0x18
};
}}
SIZE_IS(glitch::scene::IBillboard, 0x4); // estimated
