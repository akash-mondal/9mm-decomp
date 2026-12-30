#include "glitch/io/CLine3dAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CLine3dAttribute::getTypeString() const
{
    return L"line3d";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CLine3dAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x15);
}

glitch::io::CLine3dAttribute::~CLine3dAttribute()
{
}
