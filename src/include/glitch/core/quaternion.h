#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/CMatrix4.h"

namespace glitch { namespace core {
// size not seen
struct quaternion {
    // inlined everywhere in the original (from Irrlicht 1.5.1)
    FORCE_INLINE quaternion() : X(0.0f), Y(0.0f), Z(0.0f), W(1.0f) {}
    FORCE_INLINE quaternion(float x, float y, float z, float w) : X(x), Y(y), Z(z), W(w) { }
    quaternion(float x, float y, float z);
    FORCE_INLINE quaternion(const vector3df& vec) { set(vec.X,vec.Y,vec.Z); }
    FORCE_INLINE quaternion(const matrix4& mat) { (*this) = mat; }
    FORCE_INLINE bool operator==(const quaternion& other) const { return ((X == other.X) && (Y == other.Y) && (Z == other.Z) && (W == other.W)); }
    FORCE_INLINE quaternion operator+(const quaternion& b) const { return quaternion(X+b.X, Y+b.Y, Z+b.Z, W+b.W); }
    FORCE_INLINE quaternion operator*(float s) const { return quaternion(s*X, s*Y, s*Z, s*W); }
    FORCE_INLINE quaternion& operator*=(float s)
    {
        X*=s;
        Y*=s;
        Z*=s;
        W*=s;
        return *this;
    }
    FORCE_INLINE quaternion& operator*=(const quaternion& other) { return (*this = other * (*this)); }
    FORCE_INLINE float dotProduct(const quaternion& q2) const { return (X * q2.X) + (Y * q2.Y) + (Z * q2.Z) + (W * q2.W); }
    FORCE_INLINE quaternion& set(float x, float y, float z, float w)
    {
        X = x;
        Y = y;
        Z = z;
        W = w;
        return *this;
    }
    FORCE_INLINE quaternion& set(const vector3df& vec) { set(vec.X, vec.Y, vec.Z); return *this; }
    FORCE_INLINE quaternion& makeInverse() { X = -X; Y = -Y; Z = -Z; return *this; }
    FORCE_INLINE void toEuler(vector3df& euler) const
    {
        const double sqw = W*W;
        const double sqx = X*X;
        const double sqy = Y*Y;
        const double sqz = Z*Z;
        euler.Z = (float) (atan2(2.0 * (X*Y +Z*W),(sqx - sqy - sqz + sqw)));
        euler.X = (float) (atan2(2.0 * (Y*Z +X*W),(-sqx - sqy + sqz + sqw)));
        euler.Y = asinf(clamp(-2.0f * (X*Z - Y*W), -1.0f, 1.0f));
    }
    FORCE_INLINE quaternion& makeIdentity()
    {
        W = 1.f;
        X = 0.f;
        Y = 0.f;
        Z = 0.f;
        return *this;
    }

    // real functions of the program
    HEADER_INLINE void getMatrix(glitch::core::matrix4 &) const; // 0x75928
    HEADER_INLINE glitch::core::quaternion &fromAngleAxis(float, const glitch::core::vector3df &); // 0x75cb0
    HEADER_INLINE glitch::core::quaternion &rotationFromTo(const glitch::core::vector3df &, const glitch::core::vector3df &); // 0x75d2e
    HEADER_INLINE void toEulerDegree(glitch::core::vector3df &) const; // 0x76204
    HEADER_INLINE glitch::core::quaternion &normalize(); // 0x84a5e
    FORCE_INLINE quaternion& operator=(const quaternion& other) { X = other.X; Y = other.Y; Z = other.Z; W = other.W; return *this; }
    HEADER_INLINE void operator=(const glitch::core::matrix4 &); // 0x84ae8
    HEADER_INLINE glitch::core::quaternion operator*(const glitch::core::quaternion &) const; // 0x895fa
    HEADER_INLINE glitch::core::quaternion &slerp(glitch::core::quaternion, glitch::core::quaternion, float); // 0x89b68
    HEADER_INLINE glitch::core::vector3df operator*(const glitch::core::vector3df &) const; // 0xa85d8
    HEADER_INLINE void getMatrix_transposed(glitch::core::matrix4 &) const; // 0xcbd40
    HEADER_INLINE void toAngleAxis(float &, glitch::core::vector3df &) const; // 0xcc126
    HEADER_INLINE glitch::core::matrix4 getMatrix() const; // 0xcc45a
    HEADER_INLINE glitch::core::quaternion &set(float, float, float); // 0xe4d76

    float X; // +0x0
    float Y; // +0x4
    float Z; // +0x8
    float W; // +0xC
};
inline quaternion::quaternion(float x, float y, float z) { set(x,y,z); }
}}
AT(glitch::core::quaternion, X, 0x0);
AT(glitch::core::quaternion, W, 0xC);
