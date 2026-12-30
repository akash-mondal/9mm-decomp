#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace core {
// size 0x24, from glitch::core::triangle3df
template<typename T0> struct triangle3d {
    bool isPointInsideFast(const glitch::core::vector3d<T0> &) const; // 0x7fb38
    glitch::core::vector3d<T0> getNormal() const; // 0x7fcbc
    bool isOnSameSide(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &) const; // 0x7ff58
    bool isPointInside(const glitch::core::vector3d<T0> &) const; // 0x800a8
    bool getIntersectionOfPlaneWithLine(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x80374
    bool getIntersectionWithLine(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x804b6
    bool getIntersectionWithLimitedLine(const glitch::core::line3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x80502

    glitch::core::vector3d<T0> pointA; // +0x0
    glitch::core::vector3d<T0> pointB; // +0xC
    glitch::core::vector3d<T0> pointC; // +0x18
};
}}
