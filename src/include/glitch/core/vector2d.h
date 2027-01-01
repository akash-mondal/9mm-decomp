#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"

namespace glitch { namespace core {
// size not seen, from glitch::core::vector2df
template<typename T0> struct vector2d {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE vector2d() : X(0), Y(0) {}
    FORCE_INLINE vector2d(T0 nx, T0 ny) : X(nx), Y(ny) {}
    FORCE_INLINE explicit vector2d(T0 n) : X(n), Y(n) {}
    FORCE_INLINE vector2d(const vector2d<T0>& other) : X(other.X), Y(other.Y) {}
    FORCE_INLINE vector2d<T0> operator-() const { return vector2d<T0>(-X, -Y); }
    FORCE_INLINE vector2d<T0>& operator=(const vector2d<T0>& other) { X = other.X; Y = other.Y; return *this; }
    FORCE_INLINE vector2d<T0> operator+(const vector2d<T0>& other) const { return vector2d<T0>(X + other.X, Y + other.Y); }
    FORCE_INLINE vector2d<T0>& operator+=(const vector2d<T0>& other) { X+=other.X; Y+=other.Y; return *this; }
    FORCE_INLINE vector2d<T0> operator+(const T0 v) const { return vector2d<T0>(X + v, Y + v); }
    FORCE_INLINE vector2d<T0>& operator+=(const T0 v) { X+=v; Y+=v; return *this; }
    FORCE_INLINE vector2d<T0> operator-(const vector2d<T0>& other) const { return vector2d<T0>(X - other.X, Y - other.Y); }
    FORCE_INLINE vector2d<T0>& operator-=(const vector2d<T0>& other) { X-=other.X; Y-=other.Y; return *this; }
    FORCE_INLINE vector2d<T0> operator-(const T0 v) const { return vector2d<T0>(X - v, Y - v); }
    FORCE_INLINE vector2d<T0>& operator-=(const T0 v) { X-=v; Y-=v; return *this; }
    FORCE_INLINE vector2d<T0> operator*(const vector2d<T0>& other) const { return vector2d<T0>(X * other.X, Y * other.Y); }
    FORCE_INLINE vector2d<T0>& operator*=(const vector2d<T0>& other) { X*=other.X; Y*=other.Y; return *this; }
    FORCE_INLINE vector2d<T0> operator*(const T0 v) const { return vector2d<T0>(X * v, Y * v); }
    FORCE_INLINE vector2d<T0>& operator*=(const T0 v) { X*=v; Y*=v; return *this; }
    FORCE_INLINE vector2d<T0> operator/(const vector2d<T0>& other) const { return vector2d<T0>(X / other.X, Y / other.Y); }
    FORCE_INLINE vector2d<T0>& operator/=(const vector2d<T0>& other) { X/=other.X; Y/=other.Y; return *this; }
    FORCE_INLINE vector2d<T0> operator/(const T0 v) const { return vector2d<T0>(X / v, Y / v); }
    FORCE_INLINE vector2d<T0>& operator/=(const T0 v) { X/=v; Y/=v; return *this; }
    FORCE_INLINE bool operator<=(const vector2d<T0>&other) const { return X<=other.X && Y<=other.Y; }
    FORCE_INLINE bool operator>=(const vector2d<T0>&other) const { return X>=other.X && Y>=other.Y; }
    FORCE_INLINE bool operator<(const vector2d<T0>&other) const { return X<other.X && Y<other.Y; }
    FORCE_INLINE bool operator>(const vector2d<T0>&other) const { return X>other.X && Y>other.Y; }
    FORCE_INLINE bool operator==(const vector2d<T0>& other) const { return equals(other); }
    FORCE_INLINE bool operator!=(const vector2d<T0>& other) const { return other.X != X || other.Y != Y; }
    FORCE_INLINE bool equals(const vector2d<T0>& other) const { return core::equals(X, other.X) && core::equals(Y, other.Y); }
    FORCE_INLINE vector2d<T0>& set(T0 nx, T0 ny) {X=nx; Y=ny; return *this; }
    FORCE_INLINE vector2d<T0>& set(const vector2d<T0>& p) { X=p.X; Y=p.Y; return *this; }
    FORCE_INLINE T0 getLength() const { return (T0)sqrt((double)(X*X + Y*Y)); }
    FORCE_INLINE T0 getLengthSQ() const { return X*X + Y*Y; }
    FORCE_INLINE T0 dotProduct(const vector2d<T0>& other) const { return X*other.X + Y*other.Y; }
    FORCE_INLINE T0 getDistanceFrom(const vector2d<T0>& other) const { return vector2d<T0>(X - other.X, Y - other.Y).getLength(); }
    FORCE_INLINE T0 getDistanceFromSQ(const vector2d<T0>& other) const { return vector2d<T0>(X - other.X, Y - other.Y).getLengthSQ(); }
    FORCE_INLINE double getAngleWith(const vector2d<T0>& b) const
    {
        double tmp = X*b.X + Y*b.Y;
        if (tmp == 0.0)
            return 90.0;
        tmp = tmp / sqrt((double)((X*X + Y*Y) * (b.X*b.X + b.Y*b.Y)));
        if (tmp < 0.0)
            tmp = -tmp;
        return atan(sqrt(1 - tmp*tmp) / tmp) * RADTODEG64;
    }
    FORCE_INLINE bool isBetweenPoints(const vector2d<T0>& begin, const vector2d<T0>& end) const
    {
        if (begin.X != end.X)
        {
            return ((begin.X <= X && X <= end.X) ||
                (begin.X >= X && X >= end.X));
        }
        else
        {
            return ((begin.Y <= Y && Y <= end.Y) ||
                (begin.Y >= Y && Y >= end.Y));
        }
    }
    FORCE_INLINE vector2d<T0> getInterpolated(const vector2d<T0>& other, double d) const
    {
        double inv = 1.0f - d;
        return vector2d<T0>((T0)(other.X*inv + X*d), (T0)(other.Y*inv + Y*d));
    }
    FORCE_INLINE vector2d<T0> getInterpolated_quadratic(const vector2d<T0>& v2, const vector2d<T0>& v3, double d) const
    {
        const double inv = 1.0f - d;
        const double mul0 = inv * inv;
        const double mul1 = 2.0f * d * inv;
        const double mul2 = d * d;
        return vector2d<T0> ((T0)(X * mul0 + v2.X * mul1 + v3.X * mul2),
            (T0)(Y * mul0 + v2.Y * mul1 + v3.Y * mul2));
    }
    FORCE_INLINE vector2d<T0>& interpolate(const vector2d<T0>& a, const vector2d<T0>& b, double d)
    {
        X = (T0)((double)b.X + ((a.X - b.X) * d));
        Y = (T0)((double)b.Y + ((a.Y - b.Y) * d));
        return *this;
    }

    // real functions of the program
    BODY_INLINE double getAngle() const
    {
        if (Y == 0) // corrected thanks to a suggestion by Jox
            return X < 0 ? 180 : 0;
        else if (X == 0)
            return Y < 0 ? 90 : 270;

        double tmp = Y / getLength();
        tmp = atan(sqrt(1 - tmp*tmp) / tmp) * RADTODEG64;

        if (X>0 && Y>0)
            return tmp + 270;
        else
        if (X>0 && Y<0)
            return tmp + 90;
        else
        if (X<0 && Y<0)
            return 90 - tmp;
        else
        if (X<0 && Y>0)
            return 270 - tmp;

        return tmp;
    }
    HEADER_INLINE glitch::core::vector2d<T0> &normalize(); // 0x400e6
    BODY_INLINE glitch::core::vector2d<T0> &rotateBy(double degrees, const glitch::core::vector2d<T0> &center = vector2d<T0>())
    {
        degrees *= DEGTORAD64;
        const T0 cs = (T0)cos(degrees);
        const T0 sn = (T0)sin(degrees);

        X -= center.X;
        Y -= center.Y;

        set((T0)(X*cs - Y*sn), (T0)(X*sn + Y*cs));

        X += center.X;
        Y += center.Y;
        return *this;
    }
    BODY_INLINE double getAngleTrig() const
    {
        if (X == 0)
            return Y < 0 ? 270 : 90;
        else
        if (Y == 0)
            return X < 0 ? 180 : 0;

        if ( Y > 0)
            if (X > 0)
                return atan(Y/X) * RADTODEG64;
            else
                return 180.0-atan(Y/-X) * RADTODEG64;
        else
            if (X > 0)
                return 360.0-atan(-Y/X) * RADTODEG64;
            else
                return 180.0+atan(-Y/-X) * RADTODEG64;
    }

    T0 X; // +0x0
    T0 Y; // +0x4
};
template<typename S, typename T0> FORCE_INLINE vector2d<T0> operator*(const S scalar, const vector2d<T0> &vector) { return vector * scalar; }
}}
