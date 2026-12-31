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
    FORCE_INLINE rect() : m_unk_0(0), m_unk_4(0), m_unk_8(0), m_unk_C(0) {}
    FORCE_INLINE rect(T0 x, T0 y, T0 x2, T0 y2) : m_unk_0(x), m_unk_4(y), m_unk_8(x2), m_unk_C(y2) {}
    FORCE_INLINE rect(const rect<T0> &other) : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4), m_unk_8(other.m_unk_8), m_unk_C(other.m_unk_C) {}
    FORCE_INLINE rect(const position2d<T0> &upperLeft, const position2d<T0> &lowerRight) : m_unk_0(upperLeft.X), m_unk_4(upperLeft.Y), m_unk_8(lowerRight.X), m_unk_C(lowerRight.Y) {}
    FORCE_INLINE rect(const position2d<T0> &pos, const dimension2d<T0> &size) : m_unk_0(pos.X), m_unk_4(pos.Y) { const T0 bottom = pos.Y + size.Height; m_unk_8 = pos.X + size.Width; m_unk_C = bottom; } // LowerRightCorner(x, y): y is computed first
    FORCE_INLINE rect<T0> &operator=(const rect<T0> &other) { m_unk_0 = other.m_unk_0; m_unk_4 = other.m_unk_4; m_unk_8 = other.m_unk_8; m_unk_C = other.m_unk_C; return *this; }
    FORCE_INLINE rect<T0> operator+(const position2d<T0>& pos) const { rect<T0> ret(*this); return ret+=pos; }
    FORCE_INLINE rect<T0> &operator+=(const position2d<T0> &pos) { m_unk_0 += pos.X; m_unk_4 += pos.Y; m_unk_8 += pos.X; m_unk_C += pos.Y; return *this; }
    FORCE_INLINE rect<T0> operator-(const position2d<T0>& pos) const { rect<T0> ret(*this); return ret-=pos; }
    FORCE_INLINE rect<T0> &operator-=(const position2d<T0> &pos) { m_unk_0 -= pos.X; m_unk_4 -= pos.Y; m_unk_8 -= pos.X; m_unk_C -= pos.Y; return *this; }
    FORCE_INLINE bool operator==(const rect<T0> &other) const { return m_unk_0 == other.m_unk_0 && m_unk_4 == other.m_unk_4 && m_unk_8 == other.m_unk_8 && m_unk_C == other.m_unk_C; }
    FORCE_INLINE bool operator!=(const rect<T0> &other) const { return !(*this == other); }
    FORCE_INLINE bool operator<(const rect<T0>& other) const { return getArea() < other.getArea(); }
    FORCE_INLINE T0 getArea() const { return getWidth() * getHeight(); }
    FORCE_INLINE bool isPointInside(const position2d<T0>& pos) const
    {
        return (m_unk_0 <= pos.X &&
            m_unk_4 <= pos.Y &&
            m_unk_8 >= pos.X &&
            m_unk_C >= pos.Y);
    }
    FORCE_INLINE bool isRectCollided(const rect<T0>& other) const
    {
        return (m_unk_C > other.m_unk_4 &&
            m_unk_4 < other.m_unk_C &&
            m_unk_8 > other.m_unk_0 &&
            m_unk_0 < other.m_unk_8);
    }
    FORCE_INLINE void clipAgainst(const rect<T0>& other)
    {
        if (other.m_unk_8 < m_unk_8)
            m_unk_8 = other.m_unk_8;
        if (other.m_unk_C < m_unk_C)
            m_unk_C = other.m_unk_C;
        if (other.m_unk_0 > m_unk_0)
            m_unk_0 = other.m_unk_0;
        if (other.m_unk_4 > m_unk_4)
            m_unk_4 = other.m_unk_4;
        if (m_unk_4 > m_unk_C)
            m_unk_4 = m_unk_C;
        if (m_unk_0 > m_unk_8)
            m_unk_0 = m_unk_8;
    }
    FORCE_INLINE T0 getWidth() const { return m_unk_8 - m_unk_0; }
    FORCE_INLINE T0 getHeight() const { return m_unk_C - m_unk_4; }
    FORCE_INLINE void repair()
    {
        if (m_unk_8 < m_unk_0)
        {
            T0 t = m_unk_8;
            m_unk_8 = m_unk_0;
            m_unk_0 = t;
        }
        if (m_unk_C < m_unk_4)
        {
            T0 t = m_unk_C;
            m_unk_C = m_unk_4;
            m_unk_4 = t;
        }
    }
    FORCE_INLINE bool isValid() const { return ((m_unk_8 >= m_unk_0) && (m_unk_C >= m_unk_4)); }
    FORCE_INLINE position2d<T0> getCenter() const { return position2d<T0>( (m_unk_0 + m_unk_8) / 2, (m_unk_4 + m_unk_C) / 2); }
    FORCE_INLINE dimension2d<T0> getSize() const { return dimension2d<T0>(getWidth(), getHeight()); }
    FORCE_INLINE void addInternalPoint(const position2d<T0>& p) { addInternalPoint(p.X, p.Y); }
    FORCE_INLINE void addInternalPoint(T0 x, T0 y)
    {
        if (x>m_unk_8)
            m_unk_8 = x;
        if (y>m_unk_C)
            m_unk_C = y;
        if (x<m_unk_0)
            m_unk_0 = x;
        if (y<m_unk_4)
            m_unk_4 = y;
    }

    // real functions of the program
    HEADER_INLINE bool constrainTo(const glitch::core::rect<T0> &other) // 0x3020e0
    {
        if (other.getWidth() < getWidth() || other.getHeight() < getHeight())
            return false;

        T0 diff = other.m_unk_8 - m_unk_8;
        if (diff < 0)
        {
            m_unk_8 += diff;
            m_unk_0 += diff;
        }

        diff = other.m_unk_C - m_unk_C;
        if (diff < 0)
        {
            m_unk_C += diff;
            m_unk_4 += diff;
        }

        diff = m_unk_0 - other.m_unk_0;
        if (diff < 0)
        {
            m_unk_0 -= diff;
            m_unk_8 -= diff;
        }

        diff = m_unk_4 - other.m_unk_4;
        if (diff < 0)
        {
            m_unk_4 -= diff;
            m_unk_C -= diff;
        }

        return true;
    }

    T0 m_unk_0; // +0x0
    T0 m_unk_4; // +0x4
    T0 m_unk_8; // +0x8
    T0 m_unk_C; // +0xC
};
}}
