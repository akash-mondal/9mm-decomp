#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size not seen
struct quaternion {
    quaternion() : X(0.f), Y(0.f), Z(0.f), W(1.f) {}
    quaternion(float x, float y, float z, float w) : X(x), Y(y), Z(z), W(w) {}
    quaternion(const glitch::core::matrix4 &mat) { *this = mat; }
    void getMatrix(glitch::core::matrix4 &) const; // 0x75928
    glitch::core::quaternion *fromAngleAxis(float, const glitch::core::vector3df &); // 0x75cb0
    glitch::core::quaternion *rotationFromTo(const glitch::core::vector3df &, const glitch::core::vector3df &); // 0x75d2e
    void toEulerDegree(glitch::core::vector3df &) const; // 0x76204
    void normalize(); // 0x84a5e
    void operator=(const glitch::core::matrix4 &); // 0x84ae8
    glitch::core::quaternion operator*(const glitch::core::quaternion &) const; // 0x895fa
    glitch::core::quaternion *slerp(glitch::core::quaternion, glitch::core::quaternion, float); // 0x89b68
    glitch::core::vector3df operator*(const glitch::core::vector3df &) const; // 0xa85d8
    void getMatrix_transposed(glitch::core::matrix4 &) const; // 0xcbd40
    void toAngleAxis(float &, glitch::core::vector3df &) const; // 0xcc126
    glitch::core::matrix4 getMatrix() const; // 0xcc45a
    void set(float, float, float); // 0xe4d76

    float X; // +0x0
    float Y; // +0x4
    float Z; // +0x8
    float W; // +0xC
};
}}
AT(glitch::core::quaternion, X, 0x0);
AT(glitch::core::quaternion, W, 0xC);
