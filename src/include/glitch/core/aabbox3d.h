#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/line3d.h"
#include "glitch/core/plane3d.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::aabbox3d<unsigned short>
template<typename T0> struct aabbox3d {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE aabbox3d(): MinEdge(-1,-1,-1), MaxEdge(1,1,1) {}
    FORCE_INLINE aabbox3d(const vector3d<T0>& min, const vector3d<T0>& max): MinEdge(min), MaxEdge(max) {}
    // the six values of a box in a data file: minimum, then maximum
    FORCE_INLINE explicit aabbox3d(const T0 *values): MinEdge(*reinterpret_cast<const vector3d<T0> *>(values)), MaxEdge(*reinterpret_cast<const vector3d<T0> *>(values + 3)) {}
    FORCE_INLINE aabbox3d(const vector3d<T0>& init): MinEdge(init), MaxEdge(init) {}
    FORCE_INLINE aabbox3d(T0 minx, T0 miny, T0 minz, T0 maxx, T0 maxy, T0 maxz): MinEdge(minx, miny, minz), MaxEdge(maxx, maxy, maxz) {}
    FORCE_INLINE bool operator==(const aabbox3d<T0>& other) const { return (MinEdge == other.MinEdge && other.MaxEdge == MaxEdge);}
    FORCE_INLINE bool operator!=(const aabbox3d<T0>& other) const { return !(MinEdge == other.MinEdge && other.MaxEdge == MaxEdge);}
    FORCE_INLINE void addInternalPoint(const vector3d<T0>& p) { addInternalPoint(p.X, p.Y, p.Z); }
    FORCE_INLINE void reset(T0 x, T0 y, T0 z) { MaxEdge.set(x,y,z); MinEdge = MaxEdge; }
    FORCE_INLINE void reset(const aabbox3d<T0>& initValue) { *this = initValue; }
    FORCE_INLINE void reset(const vector3d<T0>& initValue) { MaxEdge = initValue; MinEdge = initValue; }
    FORCE_INLINE void addInternalPoint(T0 x, T0 y, T0 z)
    {
        if (x>MaxEdge.X) MaxEdge.X = x;
        if (y>MaxEdge.Y) MaxEdge.Y = y;
        if (z>MaxEdge.Z) MaxEdge.Z = z;
        if (x<MinEdge.X) MinEdge.X = x;
        if (y<MinEdge.Y) MinEdge.Y = y;
        if (z<MinEdge.Z) MinEdge.Z = z;
    }
    FORCE_INLINE bool isPointInside(const vector3d<T0>& p) const
    {
        return (p.X >= MinEdge.X && p.X <= MaxEdge.X &&
            p.Y >= MinEdge.Y && p.Y <= MaxEdge.Y &&
            p.Z >= MinEdge.Z && p.Z <= MaxEdge.Z);
    }
    FORCE_INLINE bool isPointTotalInside(const vector3d<T0>& p) const
    {
        return (p.X > MinEdge.X && p.X < MaxEdge.X &&
            p.Y > MinEdge.Y && p.Y < MaxEdge.Y &&
            p.Z > MinEdge.Z && p.Z < MaxEdge.Z);
    }
    FORCE_INLINE bool intersectsWithBox(const aabbox3d<T0>& other) const { return (MinEdge <= other.MaxEdge && MaxEdge >= other.MinEdge); }
    FORCE_INLINE bool isFullInside(const aabbox3d<T0>& other) const { return MinEdge >= other.MinEdge && MaxEdge <= other.MaxEdge; }
    FORCE_INLINE bool intersectsWithLine(const line3d<T0>& line) const
    {
        return intersectsWithLine(line.getMiddle(), line.getVector().normalize(),
            (T0)(line.getLength() * 0.5));
    }
    FORCE_INLINE bool intersectsWithLine(const vector3d<T0>& linemiddle, const vector3d<T0>& linevect, T0 halflength) const
    {
        const vector3d<T0> e = getExtent() * (T0)0.5;
        const vector3d<T0> t = getCenter() - linemiddle;
        if ((fabs(t.X) > e.X + halflength * fabs(linevect.X)) ||
            (fabs(t.Y) > e.Y + halflength * fabs(linevect.Y)) ||
            (fabs(t.Z) > e.Z + halflength * fabs(linevect.Z)))
            return false;
        T0 r = e.Y * (T0)fabs(linevect.Z) + e.Z * (T0)fabs(linevect.Y);
        if (fabs(t.Y*linevect.Z - t.Z*linevect.Y) > r)
            return false;
        r = e.X * (T0)fabs(linevect.Z) + e.Z * (T0)fabs(linevect.X);
        if (fabs(t.Z*linevect.X - t.X*linevect.Z) > r)
            return false;
        r = e.X * (T0)fabs(linevect.Y) + e.Y * (T0)fabs(linevect.X);
        if (fabs(t.X*linevect.Y - t.Y*linevect.X) > r)
            return false;
        return true;
    }
    FORCE_INLINE EIntersectionRelation3D classifyPlaneRelation(const plane3d<T0>& plane) const
    {
        vector3d<T0> nearPoint(MaxEdge);
        vector3d<T0> farPoint(MinEdge);
        if (plane.Normal.X > (T0)0)
        {
            nearPoint.X = MinEdge.X;
            farPoint.X = MaxEdge.X;
        }
        if (plane.Normal.Y > (T0)0)
        {
            nearPoint.Y = MinEdge.Y;
            farPoint.Y = MaxEdge.Y;
        }
        if (plane.Normal.Z > (T0)0)
        {
            nearPoint.Z = MinEdge.Z;
            farPoint.Z = MaxEdge.Z;
        }
        if (plane.Normal.dotProduct(nearPoint) + plane.D > (T0)0)
            return ISREL3D_FRONT;
        if (plane.Normal.dotProduct(farPoint) + plane.D > (T0)0)
            return ISREL3D_CLIPPED;
        return ISREL3D_BACK;
    }
    FORCE_INLINE vector3d<T0> getCenter() const { return (MinEdge + MaxEdge) / 2; }
    FORCE_INLINE vector3d<T0> getExtent() const { return MaxEdge - MinEdge; }
    FORCE_INLINE bool isEmpty() const { return MinEdge.equals(MaxEdge); }
    FORCE_INLINE void repair()
    {
        T0 t;
        if (MinEdge.X > MaxEdge.X)
        { t=MinEdge.X; MinEdge.X = MaxEdge.X; MaxEdge.X=t; }
        if (MinEdge.Y > MaxEdge.Y)
        { t=MinEdge.Y; MinEdge.Y = MaxEdge.Y; MaxEdge.Y=t; }
        if (MinEdge.Z > MaxEdge.Z)
        { t=MinEdge.Z; MinEdge.Z = MaxEdge.Z; MaxEdge.Z=t; }
    }
    FORCE_INLINE aabbox3d<T0> getInterpolated(const aabbox3d<T0>& other, float d) const
    {
        float inv = 1.0f - d;
        return aabbox3d<T0>((other.MinEdge*inv) + (MinEdge*d),
            (other.MaxEdge*inv) + (MaxEdge*d));
    }
    FORCE_INLINE T0 getVolume() const { const vector3d<T0> e = getExtent(); return e.X * e.Y * e.Z; }
    FORCE_INLINE T0 getArea() const { const vector3d<T0> e = getExtent(); return 2*(e.X*e.Y + e.X*e.Z + e.Y*e.Z); }

    // real functions of the program
    HEADER_INLINE void getEdges(glitch::core::vector3d<T0> *) const; // 0x223f6
    HEADER_INLINE bool intersectsWithLine_impl_1d(T0, T0, T0, T0, T0 &, T0 &) const; // 0x7fdca
    HEADER_INLINE bool intersectsWithSegment(const glitch::core::line3d<T0> &, T0 &, T0 &) const; // 0x7fe8a
    HEADER_INLINE void addInternalBox(const glitch::core::aabbox3d<T0> &); // 0xed3f8

    glitch::core::vector3d<T0> MinEdge; // +0x0
    glitch::core::vector3d<T0> MaxEdge; // +0xC
};
}}
