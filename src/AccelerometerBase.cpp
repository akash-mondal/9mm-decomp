#include "game/IUpdatable.h"
#include "game/AccelerometerBase.h"
#include "game/GyroscopeControl.h"
#include <math.h>
#include "functions.h"
#include "globals.h"

namespace {

const float kEpsilon = 1e-6f;
const float kHalfPi = 1.5707963705062866f;

}

DEFINED_IN_HEADER(IUpdatable::~IUpdatable()
{
})

void AccelerometerBase::update(float)
{
    m_unk_1C = m_unk_4;
    m_unk_20 = m_unk_8;
    m_unk_24 = m_unk_C;
    m_unk_34 = m_unk_C;
    m_unk_28 = m_unk_C;
}

AccelerometerBase::~AccelerometerBase()
{
}

void AccelerometerBase::moved(float x, float y, float z)
{
    m_unk_10 = m_unk_4;
    m_unk_14 = m_unk_8;
    m_unk_18 = m_unk_C;

    m_unk_4 = x;
    m_unk_8 = y;
    m_unk_C = z;

    m_unk_10 = x - m_unk_10;
    m_unk_14 = y - m_unk_14;
    m_unk_18 = z - m_unk_18;

    if (!(x < m_unk_28))
        m_unk_28 = x;
    if (!(x < m_unk_34))
        m_unk_34 = x;
    if (!(y < m_unk_2C))
        m_unk_2C = y;
    if (!(y < m_unk_38))
        m_unk_38 = y;
    if (!(m_unk_30 < z))
        m_unk_30 = z;
    if (!(z < m_unk_3C))
        m_unk_3C = z;

    _calcAngles();

    if (m_unk_58)
        m_unk_58->onEvent(m_unk_4, m_unk_8, m_unk_C,
                          m_unk_44, m_unk_4C, m_unk_54);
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

AccelerometerBase::AccelerometerBase()
{
    m_unk_C = 0.0f;
    m_unk_8 = 0.0f;
    m_unk_4 = 0.0f;
    m_unk_18 = 0.0f;
    m_unk_14 = 0.0f;
    m_unk_10 = 0.0f;
    m_unk_50 = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_40 = 0.0f;
    _calcAngles();
    m_unk_1C = m_unk_4;
    m_unk_20 = m_unk_8;
    float amount = m_unk_C;
    m_unk_24 = amount;
    m_unk_34 = amount;
    m_unk_28 = amount;
    m_unk_58 = 0;
}
