#include "glitch/io/CIntAttribute.h"
#include "functions.h"
#include "globals.h"

void glitch::io::CIntAttribute::setString(const char *value)
{
    m_int = atoi(value);
}

void glitch::io::CIntAttribute::setFloat(float value)
{
    m_int = static_cast<int>(value);
}

float glitch::io::CIntAttribute::getFloat()
{
    return static_cast<float>(m_int);
}

int glitch::io::CIntAttribute::getInt()
{
    return m_int;
}

const wchar_t *glitch::io::CIntAttribute::getTypeString() const
{
    return L"int";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CIntAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0);
}

void glitch::io::CIntAttribute::setInt(int value)
{
    m_int = value;
}

glitch::io::CIntAttribute::~CIntAttribute()
{
}

bool glitch::io::CIntAttribute::getBool()
{
    return m_int != 0;
}

glitch::core::stringw glitch::io::CIntAttribute::getStringW()
{
    return glitch::core::int2stringw(m_int);
}
