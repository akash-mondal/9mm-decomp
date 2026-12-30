#include "glitch/io/CVector4DIAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CVector4DIAttribute::getTypeString() const
{
    return L"vector4di";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CVector4DIAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0xc);
}

glitch::io::CVector4DIAttribute::~CVector4DIAttribute()
{
}
