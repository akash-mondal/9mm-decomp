#include "glitch/io/CStringWArrayAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CStringWArrayAttribute::getTypeString() const
{
    return L"stringwarray";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CStringWArrayAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x16);
}

glitch::io::CStringWArrayAttribute::~CStringWArrayAttribute()
{
}
