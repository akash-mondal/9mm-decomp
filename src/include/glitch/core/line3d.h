#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace core {
// size 0x18, from glitch::core::line3df
template<typename T0> struct line3d {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE line3d() : start(0,0,0), end(1,1,1) {}
    FORCE_INLINE line3d(T0 xa, T0 ya, T0 za, T0 xb, T0 yb, T0 zb) : start(xa, ya, za), end(xb, yb, zb) {}
    FORCE_INLINE line3d(const vector3d<T0>& start, const vector3d<T0>& end) : start(start), end(end) {}
    FORCE_INLINE line3d<T0> operator+(const vector3d<T0>& point) const { return line3d<T0>(start + point, end + point); }
    FORCE_INLINE line3d<T0>& operator+=(const vector3d<T0>& point) { start += point; end += point; return *this; }
    FORCE_INLINE line3d<T0> operator-(const vector3d<T0>& point) const { return line3d<T0>(start - point, end - point); }
    FORCE_INLINE line3d<T0>& operator-=(const vector3d<T0>& point) { start -= point; end -= point; return *this; }
    FORCE_INLINE bool operator==(const line3d<T0>& other) const
    { return (start==other.start && end==other.end) || (end==other.start && start==other.end);}
    FORCE_INLINE bool operator!=(const line3d<T0>& other) const
    { return !(start==other.start && end==other.end) || (end==other.start && start==other.end);}
    FORCE_INLINE void setLine(const T0& xa, const T0& ya, const T0& za, const T0& xb, const T0& yb, const T0& zb)
    {start.set(xa, ya, za); end.set(xb, yb, zb);}
    FORCE_INLINE void setLine(const vector3d<T0>& nstart, const vector3d<T0>& nend) {start.set(nstart); end.set(nend);}
    FORCE_INLINE void setLine(const line3d<T0>& line) {start.set(line.start); end.set(line.end);}
    FORCE_INLINE T0 getLength() const { return start.getDistanceFrom(end); }
    FORCE_INLINE T0 getLengthSQ() const { return start.getDistanceFromSQ(end); }
    FORCE_INLINE vector3d<T0> getMiddle() const { return (start + end) * (T0)0.5; }
    FORCE_INLINE vector3d<T0> getVector() const { return end - start; }
    FORCE_INLINE bool isPointBetweenStartAndEnd(const vector3d<T0>& point) const { return point.isBetweenPoints(start, end); }
    FORCE_INLINE bool getIntersectionWithSphere(vector3d<T0> sorigin, T0 sradius, double& outdistance) const
    {
        const vector3d<T0> q = sorigin - start;
        T0 c = q.getLength();
        T0 v = q.dotProduct(getVector().normalize());
        T0 d = sradius * sradius - (c*c - v*v);
        if (d < 0.0)
            return false;
        outdistance = v - sqrt((double)d);
        return true;
    }

    // real functions of the program
    HEADER_INLINE glitch::core::vector3d<T0> getClosestPoint(const glitch::core::vector3d<T0> &) const; // 0x11baa

    glitch::core::vector3d<T0> start; // +0x0
    glitch::core::vector3d<T0> end; // +0xC
};
}}
