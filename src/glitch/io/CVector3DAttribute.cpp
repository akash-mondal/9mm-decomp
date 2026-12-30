#include "glitch/io/CVector3DAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CVector3DAttribute::getTypeString() const
{
    return L"vector3d";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CVector3DAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(8);
}

glitch::io::CVector3DAttribute::~CVector3DAttribute()
{
}
