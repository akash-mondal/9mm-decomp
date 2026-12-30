#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::aabbox3d<unsigned short>
template<typename T0> struct aabbox3d {
    void getEdges(glitch::core::vector3d<T0> *) const; // 0x223f6
    bool intersectsWithLine_impl_1d(T0, T0, T0, T0, T0 &, T0 &) const; // 0x7fdca
    bool intersectsWithSegment(const glitch::core::line3d<T0> &, T0 &, T0 &) const; // 0x7fe8a
    void addInternalBox(const glitch::core::aabbox3d<T0> &); // 0xed3f8

    glitch::core::vector3d<T0> MinEdge; // +0x0
    glitch::core::vector3d<T0> MaxEdge; // +0xC
};
}}
