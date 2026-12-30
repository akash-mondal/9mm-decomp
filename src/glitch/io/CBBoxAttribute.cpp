#include "glitch/io/CBBoxAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CBBoxAttribute::getTypeString() const
{
    return L"box3d";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CBBoxAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x11);
}

glitch::io::CBBoxAttribute::~CBBoxAttribute()
{
}
