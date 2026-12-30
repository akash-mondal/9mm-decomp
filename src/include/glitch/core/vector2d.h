#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::vector2df
template<typename T0> struct vector2d {
    vector2d() : X(0), Y(0) {}
    vector2d(T0 nx, T0 ny) : X(nx), Y(ny) {}
    explicit vector2d(T0 n) : X(n), Y(n) {}
    vector2d(const vector2d<T0> &other) : X(other.X), Y(other.Y) {}

    double getAngle() const; // 0x199fa
    glitch::core::vector2d<T0> *normalize(); // 0x400e6
    glitch::core::vector2d<T0> *rotateBy(double, const glitch::core::vector2d<T0> &); // 0xb14dc
    double getAngleTrig() const; // 0xb1584

    T0 X; // +0x0
    T0 Y; // +0x4
};
}}
