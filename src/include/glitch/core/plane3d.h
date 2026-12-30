#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::plane3df
template<typename T0> struct plane3d {
    bool getIntersectionWithLine(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x192d6
    bool getIntersectionWithLimitedLine(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x1949e
    void setPlane(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &); // 0x802a6
    bool getIntersectionWithPlane(const glitch::core::plane3d<T0> &, glitch::core::vector3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x1124c6
    bool getIntersectionWithPlanes(const glitch::core::plane3d<T0> &, const glitch::core::plane3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x1126ac

    glitch::core::vector3d<T0> Normal; // +0x0
    T0 D; // +0xC
};
}}
