#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"

namespace glitch { namespace core {
// size 0xC, from glitch::core::vector3df
template<typename T0> struct vector3d {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    inline vector3d() : X((T0)0), Y((T0)0), Z((T0)0) {}
    inline vector3d(T0 nx, T0 ny, T0 nz) : X(nx), Y(ny), Z(nz) {}
    inline explicit vector3d(T0 n) : X(n), Y(n), Z(n) {}
    inline vector3d(const vector3d<T0>& other) : X(other.X), Y(other.Y), Z(other.Z) {}
    inline explicit vector3d(const T0 *v) : X(v[0]), Y(v[1]), Z(v[2]) {}
    FORCE_INLINE vector3d<T0> operator-() const { return vector3d<T0>(-X, -Y, -Z); }
    FORCE_INLINE vector3d<T0>& operator=(const vector3d<T0>& other) { X = other.X; Y = other.Y; Z = other.Z; return *this; }
    FORCE_INLINE vector3d<T0> operator+(const vector3d<T0>& other) const { return vector3d<T0>(X + other.X, Y + other.Y, Z + other.Z); }
    FORCE_INLINE vector3d<T0>& operator+=(const vector3d<T0>& other) { X+=other.X; Y+=other.Y; Z+=other.Z; return *this; }
    FORCE_INLINE vector3d<T0> operator+(const T0 val) const { return vector3d<T0>(X + val, Y + val, Z + val); }
    FORCE_INLINE vector3d<T0>& operator+=(const T0 val) { X+=val; Y+=val; Z+=val; return *this; }
    FORCE_INLINE vector3d<T0> operator-(const vector3d<T0>& other) const { return vector3d<T0>(X - other.X, Y - other.Y, Z - other.Z); }
    FORCE_INLINE vector3d<T0>& operator-=(const vector3d<T0>& other) { X-=other.X; Y-=other.Y; Z-=other.Z; return *this; }
    FORCE_INLINE vector3d<T0> operator-(const T0 val) const { return vector3d<T0>(X - val, Y - val, Z - val); }
    FORCE_INLINE vector3d<T0>& operator-=(const T0 val) { X-=val; Y-=val; Z-=val; return *this; }
    FORCE_INLINE vector3d<T0> operator*(const vector3d<T0>& other) const { return vector3d<T0>(X * other.X, Y * other.Y, Z * other.Z); }
    FORCE_INLINE vector3d<T0>& operator*=(const vector3d<T0>& other) { X*=other.X; Y*=other.Y; Z*=other.Z; return *this; }
    FORCE_INLINE vector3d<T0> operator*(const T0 v) const { return vector3d<T0>(X * v, Y * v, Z * v); }
    FORCE_INLINE vector3d<T0>& operator*=(const T0 v) { X*=v; Y*=v; Z*=v; return *this; }
    FORCE_INLINE vector3d<T0> operator/(const T0 v) const { T0 i=(T0)1.0/v; return vector3d<T0>(X * i, Y * i, Z * i); }
    FORCE_INLINE vector3d<T0>& operator/=(const T0 v) { T0 i=(T0)1.0/v; X*=i; Y*=i; Z*=i; return *this; }
    FORCE_INLINE bool operator<=(const vector3d<T0>&other) const { return X<=other.X && Y<=other.Y && Z<=other.Z;}
    FORCE_INLINE bool operator>=(const vector3d<T0>&other) const { return X>=other.X && Y>=other.Y && Z>=other.Z;}
    FORCE_INLINE bool operator<(const vector3d<T0>&other) const { return X<other.X && Y<other.Y && Z<other.Z;}
    FORCE_INLINE bool operator>(const vector3d<T0>&other) const { return X>other.X && Y>other.Y && Z>other.Z;}
    FORCE_INLINE bool operator==(const vector3d<T0>& other) const { return X == other.X && Y == other.Y && Z == other.Z; }
    FORCE_INLINE bool operator!=(const vector3d<T0>& other) const { return !(*this == other); }
    FORCE_INLINE bool equals(const vector3d<T0>& other, const T0 tolerance = (T0)ROUNDING_ERROR_32) const
    {
        return core::equals(X, other.X, tolerance) &&
            core::equals(Y, other.Y, tolerance) &&
            core::equals(Z, other.Z, tolerance);
    }
    FORCE_INLINE vector3d<T0>& set(const T0 nx, const T0 ny, const T0 nz) {X=nx; Y=ny; Z=nz; return *this;}
    FORCE_INLINE vector3d<T0>& set(const vector3d<T0>& p) {X=p.X; Y=p.Y; Z=p.Z;return *this;}
    FORCE_INLINE T0 getLength() const { return (T0) sqrt((double)(X*X + Y*Y + Z*Z)); }
    FORCE_INLINE T0 getLengthSQ() const { return X*X + Y*Y + Z*Z; }
    FORCE_INLINE T0 dotProduct(const vector3d<T0>& other) const { return X*other.X + Y*other.Y + Z*other.Z; }
    FORCE_INLINE T0 getDistanceFrom(const vector3d<T0>& other) const { return vector3d<T0>(X - other.X, Y - other.Y, Z - other.Z).getLength(); }
    FORCE_INLINE T0 getDistanceFromSQ(const vector3d<T0>& other) const { return vector3d<T0>(X - other.X, Y - other.Y, Z - other.Z).getLengthSQ(); }
    FORCE_INLINE vector3d<T0> crossProduct(const vector3d<T0>& p) const { return vector3d<T0>((-p.Y) * Z + p.Z * Y, (-p.Z) * X + p.X * Z, (-p.X) * Y + p.Y * X); }
    FORCE_INLINE vector3d<T0>& setLength(T0 newlength) { normalize(); return (*this *= newlength); }
    FORCE_INLINE vector3d<T0>& invert() { X *= -1.0f; Y *= -1.0f; Z *= -1.0f; return *this; }
    FORCE_INLINE vector3d<T0> getInterpolated(const vector3d<T0>& other, double d) const
    {
        const double inv = 1.0 - d;
        return vector3d<T0>((T0)(other.X*inv + X*d), (T0)(other.Y*inv + Y*d), (T0)(other.Z*inv + Z*d));
    }
    FORCE_INLINE vector3d<T0> getInterpolated_quadratic(const vector3d<T0>& v2, const vector3d<T0>& v3, double d) const
    {
        const double inv = (T0) 1.0 - d;
        const double mul0 = inv * inv;
        const double mul1 = (T0) 2.0 * d * inv;
        const double mul2 = d * d;
        return vector3d<T0> ((T0)(X * mul0 + v2.X * mul1 + v3.X * mul2),
            (T0)(Y * mul0 + v2.Y * mul1 + v3.Y * mul2),
            (T0)(Z * mul0 + v2.Z * mul1 + v3.Z * mul2));
    }
    FORCE_INLINE vector3d<T0>& interpolate(const vector3d<T0>& a, const vector3d<T0>& b, double d)
    {
        X = (T0)((double)b.X + ((a.X - b.X) * d));
        Y = (T0)((double)b.Y + ((a.Y - b.Y) * d));
        Z = (T0)((double)b.Z + ((a.Z - b.Z) * d));
        return *this;
    }
    FORCE_INLINE vector3d<T0> rotationToDirection(const vector3d<T0> & forwards = vector3d<T0>(0, 0, 1)) const
    {
        const double cr = cos(core::DEGTORAD64 * X);
        const double sr = sin(core::DEGTORAD64 * X);
        const double cp = cos(core::DEGTORAD64 * Y);
        const double sp = sin(core::DEGTORAD64 * Y);
        const double cy = cos(core::DEGTORAD64 * Z);
        const double sy = sin(core::DEGTORAD64 * Z);
        const double srsp = sr*sp;
        const double crsp = cr*sp;
        const double pseudoMatrix[] = {
            (cp*cy), (cp*sy), (-sp),
                (srsp*cy-cr*sy), (srsp*sy+cr*cy), (sr*cp),
                (crsp*cy+sr*sy), (crsp*sy-sr*cy), (cr*cp)};
        return vector3d<T0>(
            (T0)(forwards.X * pseudoMatrix[0] +
            forwards.Y * pseudoMatrix[3] +
            forwards.Z * pseudoMatrix[6]),
            (T0)(forwards.X * pseudoMatrix[1] +
            forwards.Y * pseudoMatrix[4] +
            forwards.Z * pseudoMatrix[7]),
            (T0)(forwards.X * pseudoMatrix[2] +
            forwards.Y * pseudoMatrix[5] +
            forwards.Z * pseudoMatrix[8]));
    }
    FORCE_INLINE void getAs4Values(T0* array) const { array[0] = X; array[1] = Y; array[2] = Z; array[3] = 0; }

    // real functions of the program
    glitch::core::vector3d<T0> &normalize() // 0x11274
    {
        T0 length = X * X + Y * Y + Z * Z;
        if (length == 0)
            return *this;
        length = (T0)1.0 / sqrtf(length);
        X *= length;
        Y *= length;
        Z *= length;
        return *this;
    }
    HEADER_INLINE bool isBetweenPoints(const glitch::core::vector3d<T0> &, const glitch::core::vector3d<T0> &) const; // 0x193c6
    void rotateXYBy(double degrees, const glitch::core::vector3d<T0> &center = vector3d<T0>()) // 0x1e794
    {
        degrees *= DEGTORAD64;
        const T0 cs = (T0)cos(degrees);
        const T0 sn = (T0)sin(degrees);
        X -= center.X;
        Y -= center.Y;
        set(X * cs - Y * sn, X * sn + Y * cs, Z);
        X += center.X;
        Y += center.Y;
    }
    void rotateYZBy(double degrees, const glitch::core::vector3d<T0> &center = vector3d<T0>()) // 0x1e83a
    {
        degrees *= DEGTORAD64;
        const T0 cs = (T0)cos(degrees);
        const T0 sn = (T0)sin(degrees);
        Z -= center.Z;
        Y -= center.Y;
        set(X, Y * cs - Z * sn, Y * sn + Z * cs);
        Z += center.Z;
        Y += center.Y;
    }
    void rotateXZBy(double degrees, const glitch::core::vector3d<T0> &center = vector3d<T0>()) // 0x12189e
    {
        degrees *= DEGTORAD64;
        const T0 cs = (T0)cos(degrees);
        const T0 sn = (T0)sin(degrees);
        X -= center.X;
        Z -= center.Z;
        set(X * cs - Z * sn, Y, X * sn + Z * cs);
        X += center.X;
        Z += center.Z;
    }
    glitch::core::vector3d<T0> operator/(const glitch::core::vector3d<T0> &other) const { return vector3d<T0>(X / other.X, Y / other.Y, Z / other.Z); } // 0x34e3d0
    void operator/=(const glitch::core::vector3d<T0> &other) { X /= other.X; Y /= other.Y; Z /= other.Z; } // 0x362a3e
    HEADER_INLINE glitch::core::vector3d<T0> getHorizontalAngle() const // 0x362c90
    {
        vector3d<T0> angle;

        angle.Y = (T0)(atan2(X, Z) * RADTODEG64);

        if (angle.Y < 0.0f)
            angle.Y += 360.0f;
        if (angle.Y >= 360.0f)
            angle.Y -= 360.0f;

        const double z1 = sqrt(X*X + Z*Z);

        angle.X = (T0)(atan2(z1, (double)Y) * RADTODEG64 - 90.0);

        if (angle.X < 0.0f)
            angle.X += 360.0f;
        if (angle.X >= 360.0f)
            angle.X -= 360.0f;

        return angle;
    }

    T0 X; // +0x0
    T0 Y; // +0x4
    T0 Z; // +0x8
};
template<typename S, typename T0> FORCE_INLINE vector3d<T0> operator*(const S scalar, const vector3d<T0> &vector) { return vector * scalar; }
}}
