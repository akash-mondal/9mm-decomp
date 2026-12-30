#include "glitch/io/CFloatAttribute.h"
#include "functions.h"
#include "globals.h"

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CFloatAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(1);
}

void glitch::io::CFloatAttribute::setString(const char *value)
{
    float amount;
    glitch::core::fast_atof_move(value, *&amount);
    m_float = amount;
}

void glitch::io::CFloatAttribute::setFloat(float value)
{
    m_float = value;
}

const wchar_t *glitch::io::CFloatAttribute::getTypeString() const
{
    return L"float";
}

void glitch::io::CFloatAttribute::setInt(int value)
{
    m_float = static_cast<float>(value);
}

float glitch::io::CFloatAttribute::getFloat()
{
    return m_float;
}

int glitch::io::CFloatAttribute::getInt()
{
    return static_cast<int>(m_float);
}

glitch::io::CFloatAttribute::~CFloatAttribute()
{
}

bool glitch::io::CFloatAttribute::getBool()
{
    return m_float != 0.0f;
}
