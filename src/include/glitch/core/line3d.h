#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace core {
// size 0x18, from glitch::core::line3df
template<typename T0> struct line3d {
    line3d() : start(0, 0, 0), end(1, 1, 1) {}

    glitch::core::vector3d<T0> getClosestPoint(const glitch::core::vector3d<T0> &) const; // 0x11baa

    glitch::core::vector3d<T0> start; // +0x0
    glitch::core::vector3d<T0> end; // +0xC
};
}}
