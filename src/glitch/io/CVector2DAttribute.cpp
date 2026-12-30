#include "glitch/io/CVector2DAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CVector2DAttribute::getTypeString() const
{
    return L"vector2d";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CVector2DAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(7);
}

glitch::io::CVector2DAttribute::~CVector2DAttribute()
{
}
