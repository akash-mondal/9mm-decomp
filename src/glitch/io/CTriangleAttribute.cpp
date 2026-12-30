#include "glitch/io/CTriangleAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CTriangleAttribute::getTypeString() const
{
    return L"triangle";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CTriangleAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x13);
}

glitch::io::CTriangleAttribute::~CTriangleAttribute()
{
}
