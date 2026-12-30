#include "glitch/io/CPlaneAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CPlaneAttribute::getTypeString() const
{
    return L"plane";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CPlaneAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x12);
}

glitch::io::CPlaneAttribute::~CPlaneAttribute()
{
}
