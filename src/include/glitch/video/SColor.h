#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace video {
// size not seen
struct SColor {
    glitch::video::SColor getInterpolated(const glitch::video::SColor &, float) const; // 0x28be4

    unsigned char c[4]; // +0x0
};
}}
AT(glitch::video::SColor, c, 0x0);
