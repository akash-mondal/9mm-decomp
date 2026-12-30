#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::dimension2d<unsigned int>
template<typename T0> struct dimension2d {

    T0 Width; // +0x0
    T0 Height; // +0x4
};
}}
