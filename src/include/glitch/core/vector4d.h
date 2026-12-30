#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::vector4d<int>
template<typename T0> struct vector4d {

    T0 X; // +0x0
    T0 Y; // +0x4
    T0 Z; // +0x8
    T0 W; // +0xC
};
}}
