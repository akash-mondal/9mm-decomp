#include "game/AccelerometerBase.h"
#include <math.h>

namespace {

const float kEpsilon = 1e-6f;
const float kHalfPi = 1.5707963705062866f;

}

void AccelerometerBase::_calcAngles()
{
    m_unk_40 = m_unk_44;
    if (__builtin_fabsf(m_unk_4) <= kEpsilon) {
        m_unk_44 = m_unk_44 > 0.0f ? kHalfPi : -kHalfPi;
    } else {
        m_unk_44 = static_cast<float>(
            atan2(static_cast<double>(m_unk_8), static_cast<double>(m_unk_4)));
    }

    m_unk_48 = m_unk_4C;
    if (__builtin_fabsf(m_unk_8) <= kEpsilon) {
        m_unk_4C = m_unk_4C > 0.0f ? kHalfPi : -kHalfPi;
    } else {
        m_unk_4C = static_cast<float>(
            atan2(static_cast<double>(m_unk_C), static_cast<double>(m_unk_8)));
    }

    m_unk_50 = m_unk_54;
    if (__builtin_fabsf(m_unk_C) <= kEpsilon) {
        m_unk_54 = m_unk_54 > 0.0f ? kHalfPi : -kHalfPi;
    } else {
        m_unk_54 = static_cast<float>(
            atan2(static_cast<double>(m_unk_4), static_cast<double>(m_unk_C)));
    }
}
