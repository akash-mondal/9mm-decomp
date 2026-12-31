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
    FORCE_INLINE vector4d<T0> &operator=(const vector4d<T0> &other)
    {
        typedef T0 Values[4];
        const Values &values = reinterpret_cast<const Values &>(other);
        X = values[0];
        Y = values[1];
        Z = values[2];
        W = values[3];
        return *this;
    }
    FORCE_INLINE bool operator==(const vector4d<T0> &other) const { return X == other.X && Y == other.Y && Z == other.Z && W == other.W; }
    FORCE_INLINE bool operator!=(const vector4d<T0> &other) const { return !(*this == other); }

    T0 X, Y, Z, W;
};
}}
