#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core {
// size about 0x44 (never allocated alone), from glitch::core::matrix4
template<typename T0> struct CMatrix4 {
    enum eConstructor { E_CONSTRUCTOR_0 = 0, E_CONSTRUCTOR_1 = 1, E_CONSTRUCTOR_2 = 2, E_CONSTRUCTOR_4 = 4 }; // values seen in the code, names unknown
    CMatrix4(const glitch::core::CMatrix4<T0> &, typename glitch::core::CMatrix4<T0>::eConstructor); // 0x2396a
    CMatrix4(typename glitch::core::CMatrix4<T0>::eConstructor constructor) : definitelyIdentityMatrix(false) // 0x89b34
    {
        if (constructor > 1) {
            __builtin_memset(M, 0, 16 * sizeof(T0));
            M[0] = static_cast<T0>(1);
            M[5] = static_cast<T0>(1);
            M[10] = static_cast<T0>(1);
            M[15] = static_cast<T0>(1);
            definitelyIdentityMatrix = true;
        }
    }
    void multiplyWith1x4Matrix(T0 *) const; // 0x232ea
    void getTransposed(glitch::core::CMatrix4<T0> &) const; // 0x233be
    bool getInverse(glitch::core::CMatrix4<T0> &) const; // 0x234a0
    glitch::core::CMatrix4<T0> getTransposed() const; // 0x23942
    glitch::core::vector3d<T0> getRotationDegrees() const; // 0x75f38
    glitch::core::CMatrix4<T0> *setRotationRadians(const glitch::core::vector3d<T0> &); // 0x78718
    glitch::core::CMatrix4<T0> &makeIdentity();
    glitch::core::CMatrix4<T0> *postScale(const glitch::core::vector3d<T0> &); // 0x937ee
    void transformBox(glitch::core::aabbox3d<T0> &) const; // 0xe670e
    glitch::core::CMatrix4<T0> operator*(const glitch::core::CMatrix4<T0> &) const; // 0xeda4c
    bool makeInverse(); // 0xef99e
    void transformBoxEx(glitch::core::aabbox3d<T0> &) const; // 0x11021e
    glitch::core::vector3d<T0> getScale() const; // 0x3656a4
    bool isIdentity() const; // 0x373150

    T0 M[16]; // +0x0
    bool definitelyIdentityMatrix; // +0x40
    char pad_41[3]; // +0x41
};

template<typename T0>
inline glitch::core::CMatrix4<T0> &glitch::core::CMatrix4<T0>::makeIdentity()
{
    __builtin_memset(M, 0, 16 * sizeof(T0));
    M[0] = static_cast<T0>(1);
    M[5] = static_cast<T0>(1);
    M[10] = static_cast<T0>(1);
    M[15] = static_cast<T0>(1);
    definitelyIdentityMatrix = true;
    return *this;
}

}}
