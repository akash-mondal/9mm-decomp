#include "glitch/io/CLine2dAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CLine2dAttribute::getTypeString() const
{
    return L"line2d";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CLine2dAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x14);
}

glitch::io::CLine2dAttribute::~CLine2dAttribute()
{
}
