#include "glitch/io/CNumbersAttribute.h"
#include "functions.h"
#include "globals.h"

glitch::core::triangle3df glitch::io::CNumbersAttribute::getTriangle()
{
    glitch::core::triangle3df result;
    float amount = 0.0f;
    result.pointA.X = 0.0f;
    result.pointA.Y = 0.0f;
    result.pointA.Z = 0.0f;
    result.pointB.X = 0.0f;
    result.pointB.Y = 0.0f;
    result.pointB.Z = 0.0f;
    result.pointC.X = 0.0f;
    result.pointC.Y = 0.0f;
    result.pointC.Z = 0.0f;
    if (m_isFloat) {
        float amount2 = 0.0f;
        if (m_unk_28) {
            amount2 = *m_unk_1C.begin();
        }
        result.pointA.X = amount2;
        float amount3 = 0.0f;
        if (m_unk_28 >= 2) {
            amount3 = m_unk_1C[1];
        }
        result.pointA.Y = amount3;
        float amount4 = 0.0f;
        if (m_unk_28 >= 3) {
            amount4 = m_unk_1C[2];
        }
        result.pointA.Z = amount4;
        float amount5 = 0.0f;
        if (m_unk_28 >= 4) {
            amount5 = m_unk_1C[3];
        }
        result.pointB.X = amount5;
        float amount6 = 0.0f;
        if (m_unk_28 >= 5) {
            amount6 = m_unk_1C[4];
        }
        result.pointB.Y = amount6;
        float amount7 = 0.0f;
        if (m_unk_28 >= 6) {
            amount7 = m_unk_1C[5];
        }
        result.pointB.Z = amount7;
        float amount8 = 0.0f;
        if (m_unk_28 >= 7) {
            amount8 = m_unk_1C[6];
        }
        result.pointC.X = amount8;
        float amount9 = 0.0f;
        if (m_unk_28 >= 8) {
            amount9 = m_unk_1C[7];
        }
        result.pointC.Y = amount9;
        float amount10 = 0.0f;
        if (m_unk_28 >= 9) {
            amount10 = m_unk_1C[8];
        }
        result.pointC.Z = amount10;
    } else {
        float amount11 = 0.0f;
        if (m_unk_28) {
            amount11 = static_cast<float>(*m_unk_10.begin());
        }
        result.pointA.X = amount11;
        float amount12 = 0.0f;
        if (m_unk_28 >= 2) {
            amount12 = static_cast<float>(m_unk_10[1]);
        }
        result.pointA.Y = amount12;
        float amount13 = 0.0f;
        if (m_unk_28 >= 3) {
            amount13 = static_cast<float>(m_unk_10[2]);
        }
        result.pointA.Z = amount13;
        float amount14 = 0.0f;
        if (m_unk_28 >= 4) {
            amount14 = static_cast<float>(m_unk_10[3]);
        }
        result.pointB.X = amount14;
        float amount15 = 0.0f;
        if (m_unk_28 >= 5) {
            amount15 = static_cast<float>(m_unk_10[4]);
        }
        result.pointB.Y = amount15;
        float amount16 = 0.0f;
        if (m_unk_28 >= 6) {
            amount16 = static_cast<float>(m_unk_10[5]);
        }
        result.pointB.Z = amount16;
        float amount17 = 0.0f;
        if (m_unk_28 >= 7) {
            amount17 = static_cast<float>(m_unk_10[6]);
        }
        result.pointC.X = amount17;
        float amount18 = 0.0f;
        if (m_unk_28 >= 8) {
            amount18 = static_cast<float>(m_unk_10[7]);
        }
        result.pointC.Y = amount18;
        if (m_unk_28 >= 9) {
            amount = static_cast<float>(m_unk_10[8]);
        }
        result.pointC.Z = amount;
    }
    return result;
}
