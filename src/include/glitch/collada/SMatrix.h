#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// size about 0x40 (never allocated alone)
struct SMatrix {
    const float &operator[](unsigned int index) const { return M[index]; }
    float M[16]; // +0x0, the last column is not used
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

    result[0] = lhs.M[0] * rhs[0] + lhs.M[4] * rhs[1] + lhs.M[8] * rhs[2];
    result[1] = lhs.M[1] * rhs[0] + lhs.M[5] * rhs[1] + lhs.M[9] * rhs[2];
    result[2] = lhs.M[2] * rhs[0] + lhs.M[6] * rhs[1] + lhs.M[10] * rhs[2];
    result[3] = 0;
    result[4] = lhs.M[0] * rhs[4] + lhs.M[4] * rhs[5] + lhs.M[8] * rhs[6];
    result[5] = lhs.M[1] * rhs[4] + lhs.M[5] * rhs[5] + lhs.M[9] * rhs[6];
    result[6] = lhs.M[2] * rhs[4] + lhs.M[6] * rhs[5] + lhs.M[10] * rhs[6];
    result[7] = 0;
    result[8] = lhs.M[0] * rhs[8] + lhs.M[4] * rhs[9] + lhs.M[8] * rhs[10];
    result[9] = lhs.M[1] * rhs[8] + lhs.M[5] * rhs[9] + lhs.M[9] * rhs[10];
    result[10] = lhs.M[2] * rhs[8] + lhs.M[6] * rhs[9] + lhs.M[10] * rhs[10];
    result[11] = 0;
    result[12] = lhs.M[0] * rhs[12] + lhs.M[4] * rhs[13] + lhs.M[8] * rhs[14] + lhs.M[12];
    result[13] = lhs.M[1] * rhs[12] + lhs.M[5] * rhs[13] + lhs.M[9] * rhs[14] + lhs.M[13];
    result[14] = lhs.M[2] * rhs[12] + lhs.M[6] * rhs[13] + lhs.M[10] * rhs[14] + lhs.M[14];
    result[15] = 1;
    return result;
}
}}
SIZE_IS(glitch::collada::SMatrix, 0x40); // estimated
AT(glitch::collada::SMatrix, M, 0x0);
