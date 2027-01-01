#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/position2d.h"
#include "glitch/core/dimension2d.h"

namespace glitch { namespace core {
// left, top, right, bottom (UpperLeftCorner, LowerRightCorner in Irrlicht)
// size 0x10, from glitch::core::recti
template<typename T0> struct rect {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE rect() {}
    FORCE_INLINE rect(T0 x, T0 y, T0 x2, T0 y2) : UpperLeftCorner(x, y), LowerRightCorner(x2, y2) {}
    FORCE_INLINE rect(const position2d<T0> &upperLeft, const position2d<T0> &lowerRight) : UpperLeftCorner(upperLeft), LowerRightCorner(lowerRight) {}
    FORCE_INLINE rect(const position2d<T0> &pos, const dimension2d<T0> &size) : UpperLeftCorner(pos), LowerRightCorner(pos.X + size.Width, pos.Y + size.Height) {}
    FORCE_INLINE rect<T0> operator+(const position2d<T0>& pos) const { rect<T0> ret(*this); return ret+=pos; }
    FORCE_INLINE rect<T0> &operator+=(const position2d<T0> &pos) { UpperLeftCorner.X += pos.X; UpperLeftCorner.Y += pos.Y; LowerRightCorner.X += pos.X; LowerRightCorner.Y += pos.Y; return *this; }
    FORCE_INLINE rect<T0> operator-(const position2d<T0>& pos) const { rect<T0> ret(*this); return ret-=pos; }
    FORCE_INLINE rect<T0> &operator-=(const position2d<T0> &pos) { UpperLeftCorner.X -= pos.X; UpperLeftCorner.Y -= pos.Y; LowerRightCorner.X -= pos.X; LowerRightCorner.Y -= pos.Y; return *this; }
    FORCE_INLINE bool operator==(const rect<T0> &other) const { return UpperLeftCorner.X == other.UpperLeftCorner.X && UpperLeftCorner.Y == other.UpperLeftCorner.Y && LowerRightCorner.X == other.LowerRightCorner.X && LowerRightCorner.Y == other.LowerRightCorner.Y; }
    FORCE_INLINE bool operator!=(const rect<T0> &other) const { return UpperLeftCorner != other.UpperLeftCorner || LowerRightCorner != other.LowerRightCorner; }
    FORCE_INLINE bool operator<(const rect<T0>& other) const { return getArea() < other.getArea(); }
    FORCE_INLINE T0 getArea() const { return getWidth() * getHeight(); }
    FORCE_INLINE bool isPointInside(const position2d<T0>& pos) const
    {
        return (UpperLeftCorner.X <= pos.X &&
            UpperLeftCorner.Y <= pos.Y &&
            LowerRightCorner.X >= pos.X &&
            LowerRightCorner.Y >= pos.Y);
    }
    FORCE_INLINE bool isRectCollided(const rect<T0>& other) const
    {
        return (LowerRightCorner.Y > other.UpperLeftCorner.Y &&
            UpperLeftCorner.Y < other.LowerRightCorner.Y &&
            LowerRightCorner.X > other.UpperLeftCorner.X &&
            UpperLeftCorner.X < other.LowerRightCorner.X);
    }
    FORCE_INLINE void clipAgainst(const rect<T0>& other)
    {
        if (other.LowerRightCorner.X < LowerRightCorner.X)
            LowerRightCorner.X = other.LowerRightCorner.X;
        if (other.LowerRightCorner.Y < LowerRightCorner.Y)
            LowerRightCorner.Y = other.LowerRightCorner.Y;
        if (other.UpperLeftCorner.X > UpperLeftCorner.X)
            UpperLeftCorner.X = other.UpperLeftCorner.X;
        if (other.UpperLeftCorner.Y > UpperLeftCorner.Y)
            UpperLeftCorner.Y = other.UpperLeftCorner.Y;
        if (UpperLeftCorner.Y > LowerRightCorner.Y)
            UpperLeftCorner.Y = LowerRightCorner.Y;
        if (UpperLeftCorner.X > LowerRightCorner.X)
            UpperLeftCorner.X = LowerRightCorner.X;
    }
    FORCE_INLINE T0 getWidth() const { return LowerRightCorner.X - UpperLeftCorner.X; }
    FORCE_INLINE T0 getHeight() const { return LowerRightCorner.Y - UpperLeftCorner.Y; }
    FORCE_INLINE void repair()
    {
        if (LowerRightCorner.X < UpperLeftCorner.X)
        {
            T0 t = LowerRightCorner.X;
            LowerRightCorner.X = UpperLeftCorner.X;
            UpperLeftCorner.X = t;
        }
        if (LowerRightCorner.Y < UpperLeftCorner.Y)
        {
            T0 t = LowerRightCorner.Y;
            LowerRightCorner.Y = UpperLeftCorner.Y;
            UpperLeftCorner.Y = t;
        }
    }
    FORCE_INLINE bool isValid() const { return ((LowerRightCorner.X >= UpperLeftCorner.X) && (LowerRightCorner.Y >= UpperLeftCorner.Y)); }
    FORCE_INLINE position2d<T0> getCenter() const { return position2d<T0>( (UpperLeftCorner.X + LowerRightCorner.X) / 2, (UpperLeftCorner.Y + LowerRightCorner.Y) / 2); }
    FORCE_INLINE dimension2d<T0> getSize() const { return dimension2d<T0>(getWidth(), getHeight()); }
    FORCE_INLINE void addInternalPoint(const position2d<T0>& p) { addInternalPoint(p.X, p.Y); }
    FORCE_INLINE void addInternalPoint(T0 x, T0 y)
    {
        if (x>LowerRightCorner.X)
            LowerRightCorner.X = x;
        if (y>LowerRightCorner.Y)
            LowerRightCorner.Y = y;
        if (x<UpperLeftCorner.X)
            UpperLeftCorner.X = x;
        if (y<UpperLeftCorner.Y)
            UpperLeftCorner.Y = y;
    }

    // real functions of the program
    HEADER_INLINE bool constrainTo(const glitch::core::rect<T0> &other) // 0x3020e0
    {
        if (other.getWidth() < getWidth() || other.getHeight() < getHeight())
            return false;

        T0 diff = other.LowerRightCorner.X - LowerRightCorner.X;
        if (diff < 0)
        {
            LowerRightCorner.X += diff;
            UpperLeftCorner.X += diff;
        }

        diff = other.LowerRightCorner.Y - LowerRightCorner.Y;
        if (diff < 0)
        {
            LowerRightCorner.Y += diff;
            UpperLeftCorner.Y += diff;
        }

        diff = UpperLeftCorner.X - other.UpperLeftCorner.X;
        if (diff < 0)
        {
            UpperLeftCorner.X -= diff;
            LowerRightCorner.X -= diff;
        }

        diff = UpperLeftCorner.Y - other.UpperLeftCorner.Y;
        if (diff < 0)
        {
            UpperLeftCorner.Y -= diff;
            LowerRightCorner.Y -= diff;
        }

        return true;
    }

    position2d<T0> UpperLeftCorner; // +0x0
    position2d<T0> LowerRightCorner; // +0x8
};
}}
