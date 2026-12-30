#include "glitch/io/CVector4DAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CVector4DAttribute::getTypeString() const
{
    return L"vector4d";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CVector4DAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(9);
}

glitch::io::CVector4DAttribute::~CVector4DAttribute()
{
}
