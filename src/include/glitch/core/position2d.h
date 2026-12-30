#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size 0x8, from glitch::core::position2d<int>
template<typename T0> struct position2d {

    T0 X; // +0x0
    T0 Y; // +0x4
};
}}
