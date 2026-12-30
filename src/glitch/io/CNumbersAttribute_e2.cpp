#include "glitch/io/CNumbersAttribute.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/quaternion.h"
#include "glitch/video/SColorf.h"

glitch::core::vector3df glitch::io::CNumbersAttribute::getVector3d()
{
    glitch::core::vector3df result;
    float amount = 0.0f;
    result.X = 0.0f;
    result.Y = 0.0f;
    result.Z = 0.0f;
    if (m_isFloat) {
        float amount2 = 0.0f;
        if (m_unk_28) {
            amount2 = *m_unk_1C.begin();
        }
        result.X = amount2;
        float amount3 = 0.0f;
        if (m_unk_28 >= 2) {
            amount3 = m_unk_1C[1];
        }
        result.Y = amount3;
        float amount4 = 0.0f;
        if (m_unk_28 >= 3) {
            amount4 = m_unk_1C[2];
        }
        result.Z = amount4;
    } else {
        float amount5 = 0.0f;
        if (m_unk_28) {
            amount5 = static_cast<float>(*m_unk_10.begin());
        }
        result.X = amount5;
        float amount6 = 0.0f;
        if (m_unk_28 >= 2) {
            amount6 = static_cast<float>(m_unk_10[1]);
        }
        result.Y = amount6;
        if (m_unk_28 >= 3) {
            amount = static_cast<float>(m_unk_10[2]);
        }
        result.Z = amount;
    }
    return result;
}

void glitch::io::CNumbersAttribute::setQuaternion(glitch::core::quaternion value)
{
    unsigned int i = 0;
    if (m_isFloat) {
        for (; i < m_unk_28; i = i + 1) {
            m_unk_1C[i] = 0.0f;
        }
    } else {
        for (; i < m_unk_28; i = i + 1) {
            m_unk_10[i] = 0;
        }
    }
    if (m_isFloat) {
        if (m_unk_28) {
            *m_unk_1C.begin() = value.X;
            if (m_unk_28 >= 2) {
                m_unk_1C[1] = value.Y;
            }
            if (m_unk_28 >= 3) {
                m_unk_1C[2] = value.Z;
            }
            if (m_unk_28 >= 4) {
                m_unk_1C[3] = value.W;
            }
        }
    } else if (m_unk_28) {
        *m_unk_10.begin() = static_cast<int>(value.X);
        if (m_unk_28 >= 2) {
            m_unk_10[1] = static_cast<int>(value.Y);
        }
        if (m_unk_28 >= 3) {
            m_unk_10[2] = static_cast<int>(value.Z);
        }
        if (m_unk_28 >= 4) {
            m_unk_10[3] = static_cast<int>(value.W);
        }
    }
}

void glitch::io::CNumbersAttribute::setColor(glitch::video::SColorf value)
{
    unsigned int i = 0;
    if (m_isFloat) {
        for (; i < m_unk_28; i = i + 1) {
            m_unk_1C[i] = 0.0f;
        }
    } else {
        for (; i < m_unk_28; i = i + 1) {
            m_unk_10[i] = 0;
        }
    }
    if (m_isFloat) {
        if (m_unk_28) {
            *m_unk_1C.begin() = value.m_unk_0;
            if (m_unk_28 >= 2) {
                m_unk_1C[1] = value.m_unk_4;
            }
            if (m_unk_28 >= 3) {
                m_unk_1C[2] = value.m_unk_8;
            }
            if (m_unk_28 >= 4) {
                m_unk_1C[3] = value.m_unk_C;
            }
        }
    } else if (m_unk_28) {
        *m_unk_10.begin() = static_cast<int>(value.m_unk_0 * 255.0f);
        if (m_unk_28 >= 2) {
            m_unk_10[1] = static_cast<int>(value.m_unk_4 * 255.0f);
        }
        if (m_unk_28 >= 3) {
            m_unk_10[2] = static_cast<int>(value.m_unk_8 * 255.0f);
        }
        if (m_unk_28 >= 4) {
            m_unk_10[3] = static_cast<int>(value.m_unk_C * 255.0f);
        }
    }
}
