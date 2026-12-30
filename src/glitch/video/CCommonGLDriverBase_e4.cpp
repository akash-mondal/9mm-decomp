#include "glitch/video/CCommonGLDriverBase.h"
#include "functions.h"
#include "globals.h"

void glitch::video::CCommonGLDriverBase::getColorMask(bool &enabled, bool &enabled2, bool &enabled3, bool &enabled4) const
{
    enabled = m_blendEnable.m_unk_28;
    enabled2 = m_blendEnable.m_unk_29;
    enabled3 = m_blendEnable.m_unk_2A;
    enabled4 = m_blendEnable.m_unk_2B;
}

void glitch::video::CCommonGLDriverBase::fixUpProjectionMatrix(glitch::core::matrix4 &matrix42) const
{
    matrix42.definitelyIdentityMatrix = 0;
    if (matrix42.M[0xb] != 0.0f) {
        matrix42.M[10] = matrix42.M[10] + matrix42.M[10] - 1.0f;
        matrix42.M[0xe] = matrix42.M[0xe] + matrix42.M[0xe];
    } else {
        matrix42.M[0xe] = matrix42.M[0xe] + matrix42.M[0xe] - 1.0f;
        matrix42.definitelyIdentityMatrix = 0;
        matrix42.M[10] = matrix42.M[10] + matrix42.M[10];
    }
    if (m_unk_478) {
        matrix42.M[1] = -matrix42.M[1];
        matrix42.M[5] = -matrix42.M[5];
        matrix42.M[9] = -matrix42.M[9];
        matrix42.definitelyIdentityMatrix = 0;
        matrix42.M[0xd] = -matrix42.M[0xd];
    }
    fixUpProjectionMatrixOrientation(matrix42);
}
