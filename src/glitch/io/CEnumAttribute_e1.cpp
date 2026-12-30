#include "glitch/io/CEnumAttribute.h"
#include "functions.h"
#include "globals.h"

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CEnumAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(4);
}

float glitch::io::CEnumAttribute::getFloat()
{
    return static_cast<float>(getInt());
}

void glitch::io::CEnumAttribute::setString(const char *value)
{
    m_enum = value;
}

const char *glitch::io::CEnumAttribute::getEnum()
{
    return const_cast<char *>(m_enum.c_str());
}

const wchar_t *glitch::io::CEnumAttribute::getTypeString() const
{
    return L"enum";
}

void glitch::io::CEnumAttribute::setFloat(float value)
{
    setInt(static_cast<int>(value));
}

glitch::io::CEnumAttribute::~CEnumAttribute()
{
}

glitch::core::stringw glitch::io::CEnumAttribute::getStringW()
{
    return glitch::core::stringc2stringw(m_enum);
}
