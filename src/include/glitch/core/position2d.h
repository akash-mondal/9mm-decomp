#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/dimension2d.h"

namespace glitch { namespace core {
// size 0x8, from glitch::core::position2d<int>
template<typename T0> struct position2d {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE position2d() : X(0), Y(0) {}
    FORCE_INLINE position2d(T0 x, T0 y) : X(x), Y(y) {}
    FORCE_INLINE position2d(const position2d<T0>& other) : X(other.X), Y(other.Y) {}
    FORCE_INLINE bool operator == (const position2d<T0>& other) const { return X == other.X && Y == other.Y; }
    FORCE_INLINE bool operator != (const position2d<T0>& other) const { return X != other.X || Y != other.Y; }
    FORCE_INLINE const position2d<T0>& operator+=(const position2d<T0>& other) { X += other.X; Y += other.Y; return *this; }
    FORCE_INLINE const position2d<T0>& operator-=(const position2d<T0>& other) { X -= other.X; Y -= other.Y; return *this; }
    FORCE_INLINE const position2d<T0>& operator+=(const dimension2d<T0>& other) { X += other.Width; Y += other.Height; return *this; }
    FORCE_INLINE const position2d<T0>& operator-=(const dimension2d<T0>& other) { X -= other.Width; Y -= other.Height; return *this; }
    FORCE_INLINE position2d<T0> operator-(const position2d<T0>& other) const { return position2d<T0>(X-other.X, Y-other.Y); }
    FORCE_INLINE position2d<T0> operator+(const position2d<T0>& other) const { return position2d<T0>(X+other.X, Y+other.Y); }
    FORCE_INLINE position2d<T0> operator*(const position2d<T0>& other) const { return position2d<T0>(X*other.X, Y*other.Y); }
    FORCE_INLINE position2d<T0> operator*(const T0& scalar) const { return position2d<T0>(X*scalar, Y*scalar); }
    FORCE_INLINE position2d<T0> operator+(const dimension2d<T0>& other) const { return position2d<T0>(X+other.Width, Y+other.Height); }
    FORCE_INLINE position2d<T0> operator-(const dimension2d<T0>& other) const { return position2d<T0>(X-other.Width, Y-other.Height); }
    FORCE_INLINE const position2d<T0>& operator=(const position2d<T0>& other) { X = other.X; Y = other.Y; return *this; }

    T0 X; // +0x0
    T0 Y; // +0x4
};
}}
