#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x40 (never allocated alone)
struct SMatrix {

    float m_unk_0; // +0x0
    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    char pad_C[4]; // +0xC
    float m_unk_10; // +0x10
    float m_unk_14; // +0x14
    float m_unk_18; // +0x18
    char pad_1C[4]; // +0x1C
    float m_unk_20; // +0x20
    float m_unk_24; // +0x24
    float m_unk_28; // +0x28
    char pad_2C[4]; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    char pad_3C[4]; // +0x3C
    float operator[](unsigned int index) const { return (&m_unk_0)[index]; }
};
}}

namespace glitch { namespace core {
// an affine matrix times another one that has no identity flag
template<typename T0, typename T1> CMatrix4<T0> operator*(const CMatrix4<T0> &lhs, const T1 &rhs)
{
    CMatrix4<T0> result(CMatrix4<T0>::EM4CONST_NOTHING);
    if (lhs.definitelyIdentityMatrix) {
        for (int i = 0; i < 16; ++i) {
            result[i] = rhs[i];
        }
        return result;
    }

    T0 *m = result.pointer();
    m[0] = lhs.M[0] * rhs[0] + lhs.M[4] * rhs[1] + lhs.M[8] * rhs[2];
    m[1] = lhs.M[1] * rhs[0] + lhs.M[5] * rhs[1] + lhs.M[9] * rhs[2];
    m[2] = lhs.M[2] * rhs[0] + lhs.M[6] * rhs[1] + lhs.M[10] * rhs[2];
    m[3] = 0;
    m[4] = lhs.M[0] * rhs[4] + lhs.M[4] * rhs[5] + lhs.M[8] * rhs[6];
    m[5] = lhs.M[1] * rhs[4] + lhs.M[5] * rhs[5] + lhs.M[9] * rhs[6];
    m[6] = lhs.M[2] * rhs[4] + lhs.M[6] * rhs[5] + lhs.M[10] * rhs[6];
    m[7] = 0;
    m[8] = lhs.M[0] * rhs[8] + lhs.M[4] * rhs[9] + lhs.M[8] * rhs[10];
    m[9] = lhs.M[1] * rhs[8] + lhs.M[5] * rhs[9] + lhs.M[9] * rhs[10];
    m[10] = lhs.M[2] * rhs[8] + lhs.M[6] * rhs[9] + lhs.M[10] * rhs[10];
    m[11] = 0;
    m[12] = lhs.M[0] * rhs[12] + lhs.M[4] * rhs[13] + lhs.M[8] * rhs[14] + lhs.M[12];
    m[13] = lhs.M[1] * rhs[12] + lhs.M[5] * rhs[13] + lhs.M[9] * rhs[14] + lhs.M[13];
    m[14] = lhs.M[2] * rhs[12] + lhs.M[6] * rhs[13] + lhs.M[10] * rhs[14] + lhs.M[14];
    m[15] = 1;
    return result;
}
}}
SIZE_IS(glitch::collada::SMatrix, 0x40); // estimated
AT(glitch::collada::SMatrix, m_unk_0, 0x0);
AT(glitch::collada::SMatrix, m_unk_20, 0x20);
