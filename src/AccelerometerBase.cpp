#include "game/AccelerometerBase.h"
#include "game/GyroscopeControl.h"

extern void *g_0051d738;

AccelerometerBase::AccelerometerBase()
{
    *reinterpret_cast<void **>(this) = &g_0051d738;

    m_unk_4 = 0.0f;
    m_unk_8 = 0.0f;
    m_unk_C = 0.0f;
    m_unk_10 = 0.0f;
    m_unk_14 = 0.0f;
    m_unk_18 = 0.0f;
    m_unk_40 = 0.0f;
    m_unk_48 = 0.0f;
    m_unk_50 = 0.0f;

    _calcAngles();

    m_unk_1C = m_unk_4;
    m_unk_20 = m_unk_8;
    m_unk_24 = m_unk_C;
    m_unk_34 = m_unk_C;
    m_unk_28 = m_unk_C;
    m_unk_58 = 0;
}

AccelerometerBase::~AccelerometerBase()
{
}

void AccelerometerBase::update(float)
{
    m_unk_1C = m_unk_4;
    m_unk_20 = m_unk_8;
    m_unk_24 = m_unk_C;
    m_unk_34 = m_unk_C;
    m_unk_28 = m_unk_C;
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
