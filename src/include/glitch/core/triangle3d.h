#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/line3d.h"
#include "glitch/core/plane3d.h"
#include "glitch/core/aabbox3d.h"

namespace glitch { namespace core {
// size 0x24, from glitch::core::triangle3df
template<typename T0> struct triangle3d {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE triangle3d() {}
    FORCE_INLINE triangle3d(vector3d<T0> v1, vector3d<T0> v2, vector3d<T0> v3) : pointA(v1), pointB(v2), pointC(v3) {}
    FORCE_INLINE bool operator==(const triangle3d<T0>& other) const { return other.pointA==pointA && other.pointB==pointB && other.pointC==pointC; }
    FORCE_INLINE bool operator!=(const triangle3d<T0>& other) const { return !(*this==other); }
    FORCE_INLINE bool isTotalInsideBox(const aabbox3d<T0>& box) const
    {
        return (box.isPointInside(pointA) &&
            box.isPointInside(pointB) &&
            box.isPointInside(pointC));
    }
    FORCE_INLINE vector3d<T0> closestPointOnTriangle(const vector3d<T0>& p) const
    {
        const vector3d<T0> rab = line3d<T0>(pointA, pointB).getClosestPoint(p);
        const vector3d<T0> rbc = line3d<T0>(pointB, pointC).getClosestPoint(p);
        const vector3d<T0> rca = line3d<T0>(pointC, pointA).getClosestPoint(p);
        const T0 d1 = rab.getDistanceFrom(p);
        const T0 d2 = rbc.getDistanceFrom(p);
        const T0 d3 = rca.getDistanceFrom(p);
        if (d1 < d2)
            return d1 < d3 ? rab : rca;
        return d2 < d3 ? rbc : rca;
    }
    FORCE_INLINE bool isFrontFacing(const vector3d<T0>& lookDirection) const
    {
        const vector3d<T0> n = getNormal().normalize();
        const float d = (float)n.dotProduct(lookDirection);
        return d <= 0.0f;
    }
    FORCE_INLINE plane3d<T0> getPlane() const { return plane3d<T0>(pointA, pointB, pointC); }
    FORCE_INLINE T0 getArea() const { return (pointB - pointA).crossProduct(pointC - pointA).getLength() * 0.5; }
    FORCE_INLINE void set(const vector3d<T0>& a, const vector3d<T0>& b, const vector3d<T0>& c) { pointA = a; pointB = b; pointC = c; }

    // real functions of the program
    HEADER_INLINE bool isPointInsideFast(const glitch::core::vector3d<T0> &) const; // 0x7fb38
    HEADER_INLINE glitch::core::vector3d<T0> getNormal() const; // 0x7fcbc
    HEADER_INLINE bool isOnSameSide(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &) const; // 0x7ff58
    HEADER_INLINE bool isPointInside(const glitch::core::vector3d<T0> &) const; // 0x800a8
    HEADER_INLINE bool getIntersectionOfPlaneWithLine(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x80374
    HEADER_INLINE bool getIntersectionWithLine(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x804b6
    HEADER_INLINE bool getIntersectionWithLimitedLine(const glitch::core::line3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x80502

    glitch::core::vector3d<T0> pointA; // +0x0
    glitch::core::vector3d<T0> pointB; // +0xC
    glitch::core::vector3d<T0> pointC; // +0x18
};
}}
