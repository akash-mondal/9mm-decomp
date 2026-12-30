#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/vector2d.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::line2d<int>
template<typename T0> struct line2d {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE line2d() : start(0,0), end(1,1) {}
    FORCE_INLINE line2d(T0 xa, T0 ya, T0 xb, T0 yb) : start(xa, ya), end(xb, yb) {}
    FORCE_INLINE line2d(const vector2d<T0>& start, const vector2d<T0>& end) : start(start), end(end) {}
    FORCE_INLINE line2d(const line2d<T0>& other) : start(other.start), end(other.end) {}
    FORCE_INLINE line2d<T0> operator+(const vector2d<T0>& point) const { return line2d<T0>(start + point, end + point); }
    FORCE_INLINE line2d<T0>& operator+=(const vector2d<T0>& point) { start += point; end += point; return *this; }
    FORCE_INLINE line2d<T0> operator-(const vector2d<T0>& point) const { return line2d<T0>(start - point, end - point); }
    FORCE_INLINE line2d<T0>& operator-=(const vector2d<T0>& point) { start -= point; end -= point; return *this; }
    FORCE_INLINE bool operator==(const line2d<T0>& other) const
    { return (start==other.start && end==other.end) || (end==other.start && start==other.end);}
    FORCE_INLINE bool operator!=(const line2d<T0>& other) const
    { return !(start==other.start && end==other.end) || (end==other.start && start==other.end);}
    FORCE_INLINE void setLine(const T0& xa, const T0& ya, const T0& xb, const T0& yb){start.set(xa, ya); end.set(xb, yb);}
    FORCE_INLINE void setLine(const vector2d<T0>& nstart, const vector2d<T0>& nend){start.set(nstart); end.set(nend);}
    FORCE_INLINE void setLine(const line2d<T0>& line){start.set(line.start); end.set(line.end);}
    FORCE_INLINE double getLength() const { return start.getDistanceFrom(end); }
    FORCE_INLINE T0 getLengthSQ() const { return start.getDistanceFromSQ(end); }
    FORCE_INLINE vector2d<T0> getMiddle() const { return (start + end) * (T0)0.5; }
    FORCE_INLINE vector2d<T0> getVector() const { return vector2d<T0>(start.X - end.X, start.Y - end.Y); }
    FORCE_INLINE bool intersectWith(const line2d<T0>& l, vector2d<T0>& out) const
    {
        const float commonDenominator = (l.end.Y - l.start.Y)*(end.X - start.X) -
            (l.end.X - l.start.X)*(end.Y - start.Y);
        const float numeratorA = (l.end.X - l.start.X)*(start.Y - l.start.Y) -
            (l.end.Y - l.start.Y)*(start.X -l.start.X);
        const float numeratorB = (end.X - start.X)*(start.Y - l.start.Y) -
            (end.Y - start.Y)*(start.X -l.start.X);
        if(equals(commonDenominator, 0.f))
        {
            if(equals(numeratorA, 0.f) && equals(numeratorB, 0.f))
            {
                if(l.start == start || l.end == start)
                    out = start;
                else if(l.end == end || l.start == end)
                    out = end;
                else
                    out = ((start + end + l.start + l.end) * 0.25f);
                return true;
            }
            return false;
        }
        const float uA = numeratorA / commonDenominator;
        if(uA < 0.f || uA > 1.f)
            return false;
        const float uB = numeratorB / commonDenominator;
        if(uB < 0.f || uB > 1.f)
            return false;
        out.X = start.X + uA * (end.X - start.X);
        out.Y = start.Y + uA * (end.Y - start.Y);
        return true;
    }
    FORCE_INLINE vector2d<T0> getUnitVector() const
    {
        T0 len = (T0)(1.0 / getLength());
        return vector2d<T0>((end.X - start.X) * len, (end.Y - start.Y) * len);
    }
    FORCE_INLINE double getAngleWith(const line2d<T0>& l) const
    {
        vector2d<T0> vect = getVector();
        vector2d<T0> vect2 = l.getVector();
        return vect.getAngleWith(vect2);
    }
    FORCE_INLINE T0 getPointOrientation(const vector2d<T0>& point) const
    {
        return ((end.X - start.X) * (point.Y - start.Y) -
            (point.X - start.X) * (end.Y - start.Y));
    }
    FORCE_INLINE bool isPointOnLine(const vector2d<T0>& point) const
    {
        T0 d = getPointOrientation(point);
        return (d == 0 && point.isBetweenPoints(start, end));
    }
    FORCE_INLINE bool isPointBetweenStartAndEnd(const vector2d<T0>& point) const { return point.isBetweenPoints(start, end); }
    FORCE_INLINE vector2d<T0> getClosestPoint(const vector2d<T0>& point) const
    {
        vector2d<T0> c = point - start;
        vector2d<T0> v = end - start;
        T0 d = (T0)v.getLength();
        v /= d;
        T0 t = v.dotProduct(c);
        if (t < (T0)0.0) return start;
        if (t > d) return end;
        v *= t;
        return start + v;
    }

    glitch::core::vector2d<T0> start; // +0x0
    glitch::core::vector2d<T0> end; // +0x8
};
}}
