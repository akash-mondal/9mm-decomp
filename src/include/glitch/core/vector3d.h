#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size 0xC, from glitch::core::vector3df
template<typename T0> struct vector3d {
    vector3d() : X(0), Y(0), Z(0) {}
    vector3d(T0 x, T0 y, T0 z) : X(x), Y(y), Z(z) {}
    vector3d(const vector3d &other) : X(other.X), Y(other.Y), Z(other.Z) {}
    glitch::core::vector3d<T0> *normalize(); // 0x11274
    bool isBetweenPoints(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &) const; // 0x193c6
    void rotateXYBy(double, const glitch::core::vector3d<T0> &); // 0x1e794
    void rotateYZBy(double, const glitch::core::vector3d<T0> &); // 0x1e83a
    void rotateXZBy(double, const glitch::core::vector3d<T0> &); // 0x12189e
    glitch::core::vector3d<T0> operator/(const glitch::core::vector3d<T0> &) const; // 0x34e3d0
    void operator/=(const glitch::core::vector3d<T0> &); // 0x362a3e
    glitch::core::vector3d<T0> getHorizontalAngle() const; // 0x362c90

    T0 X; // +0x0
    T0 Y; // +0x4
    T0 Z; // +0x8
};
}}
