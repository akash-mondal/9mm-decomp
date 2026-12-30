#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector2d.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::line2d<int>
template<typename T0> struct line2d {

    glitch::core::vector2d<T0> start; // +0x0
    glitch::core::vector2d<T0> end; // +0x8
};
}}
