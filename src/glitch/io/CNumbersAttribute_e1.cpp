#include "glitch/io/CNumbersAttribute.h"
#include "functions.h"
#include "globals.h"

int glitch::io::CNumbersAttribute::getInt()
{
    if (!m_unk_28) {
        return 0;
    }
    if (m_isFloat) {
        return static_cast<int>(*m_unk_1C.begin());
    }
    return *m_unk_10.begin();
}

bool glitch::io::CNumbersAttribute::isNumberList()
{
    return 1;
}

bool glitch::io::CNumbersAttribute::isFloat()
{
    return m_isFloat;
}

void glitch::io::CNumbersAttribute::setBool(bool value)
{
    setInt(static_cast<unsigned int>(value));
}

float glitch::io::CNumbersAttribute::getFloat()
{
    if (!m_unk_28) {
        return 0.0f;
    }
    if (m_isFloat) {
        return *m_unk_1C.begin();
    }
    return static_cast<float>(*m_unk_10.begin());
}

void glitch::io::CNumbersAttribute::setInt(int value)
{
    unsigned int i;
    for (i = 0; i < m_unk_28; i = i + 1) {
        if (m_isFloat) {
            m_unk_1C[i] = static_cast<float>(value);
        } else {
            m_unk_10[i] = value;
        }
    }
}

void glitch::io::CNumbersAttribute::setFloat(float value)
{
    unsigned int i;
    for (i = 0; i < m_unk_28; i = i + 1) {
        if (m_isFloat) {
            m_unk_1C[i] = value;
        } else {
            m_unk_10[i] = static_cast<int>(value);
        }
    }
}
