#include "glitch/io/CVector2DIAttribute.h"
#include "functions.h"
#include "globals.h"

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CVector2DIAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(10);
}

const wchar_t *glitch::io::CVector2DIAttribute::getTypeString() const
{
    return L"vector2di";
}

glitch::io::CVector2DIAttribute::~CVector2DIAttribute()
{
}
