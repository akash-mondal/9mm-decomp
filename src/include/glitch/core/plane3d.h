#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace core {
enum EIntersectionRelation3D { ISREL3D_FRONT = 0, ISREL3D_BACK, ISREL3D_PLANAR, ISREL3D_SPANNING, ISREL3D_CLIPPED };
// size not seen, from glitch::core::plane3df
template<typename T0> struct plane3d {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE plane3d(): Normal(0,1,0) { recalculateD(vector3d<T0>(0,0,0)); }
    FORCE_INLINE plane3d(const vector3d<T0>& MPoint, const vector3d<T0>& Normal) : Normal(Normal) { recalculateD(MPoint); }
    FORCE_INLINE plane3d(T0 px, T0 py, T0 pz, T0 nx, T0 ny, T0 nz) : Normal(nx, ny, nz) { recalculateD(vector3d<T0>(px, py, pz)); }
    FORCE_INLINE plane3d(const vector3d<T0>& point1, const vector3d<T0>& point2, const vector3d<T0>& point3) { setPlane(point1, point2, point3); }
    FORCE_INLINE plane3d(const vector3d<T0> & normal, const T0 d) : Normal(normal), D(d) { }
    FORCE_INLINE bool operator==(const plane3d<T0>& other) const { return (equals(D, other.D) && Normal==other.Normal);}
    FORCE_INLINE bool operator!=(const plane3d<T0>& other) const { return !(*this == other);}
    FORCE_INLINE void setPlane(const vector3d<T0>& point, const vector3d<T0>& nvector) { Normal = nvector; recalculateD(point); }
    FORCE_INLINE void setPlane(const vector3d<T0>& nvect, T0 d) { Normal = nvect; D = d; }
    FORCE_INLINE float getKnownIntersectionWithLine(const vector3d<T0>& linePoint1, const vector3d<T0>& linePoint2) const
    {
        vector3d<T0> vect = linePoint2 - linePoint1;
        T0 t2 = (float)Normal.dotProduct(vect);
        return (float)-((Normal.dotProduct(linePoint1) + D) / t2);
    }
    FORCE_INLINE EIntersectionRelation3D classifyPointRelation(const vector3d<T0>& point) const
    {
        const T0 d = Normal.dotProduct(point) + D;
        if (d < -ROUNDING_ERROR_32)
            return ISREL3D_BACK;
        if (d > ROUNDING_ERROR_32)
            return ISREL3D_FRONT;
        return ISREL3D_PLANAR;
    }
    FORCE_INLINE void recalculateD(const vector3d<T0>& MPoint) { D = - MPoint.dotProduct(Normal); }
    FORCE_INLINE vector3d<T0> getMemberPoint() const { return Normal * -D; }
    FORCE_INLINE bool existsIntersection(const plane3d<T0>& other) const
    {
        vector3d<T0> cross = other.Normal.crossProduct(Normal);
        return cross.getLength() > core::ROUNDING_ERROR_32;
    }
    FORCE_INLINE bool isFrontFacing(const vector3d<T0>& lookDirection) const { const float d = Normal.dotProduct(lookDirection); return d <= 0.0f; }
    FORCE_INLINE T0 getDistanceTo(const vector3d<T0>& point) const { return point.dotProduct(Normal) + D; }

    // real functions of the program
    HEADER_INLINE bool getIntersectionWithLine(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x192d6
    HEADER_INLINE bool getIntersectionWithLimitedLine(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x1949e
    HEADER_INLINE void setPlane(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &); // 0x802a6
    HEADER_INLINE bool getIntersectionWithPlane(const glitch::core::plane3d<T0> &, glitch::core::vector3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x1124c6
    HEADER_INLINE bool getIntersectionWithPlanes(const glitch::core::plane3d<T0> &, const glitch::core::plane3d<T0> &, glitch::core::vector3d<T0> &) const; // 0x1126ac

    glitch::core::vector3d<T0> Normal; // +0x0
    T0 D; // +0xC
};
}}
