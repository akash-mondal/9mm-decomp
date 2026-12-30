#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::vector4d<int>
template<typename T0> struct vector4d {
    FORCE_INLINE vector4d() {}
    FORCE_INLINE vector4d(T0 nx, T0 ny, T0 nz, T0 nw) : X(nx), Y(ny), Z(nz), W(nw) {}
    FORCE_INLINE vector4d(const vector4d<T0> &other) : X(other.X), Y(other.Y), Z(other.Z), W(other.W) {}
    FORCE_INLINE vector4d<T0> &operator=(const vector4d<T0> &other) { for (int i = 0; i < 4; ++i) v[i] = other.v[i]; return *this; }

    union {
        struct { T0 X, Y, Z, W; };
        T0 v[4];
    };
};
}}
