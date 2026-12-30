#include "glitch/io/CVector3DIAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CVector3DIAttribute::getTypeString() const
{
    return L"vector3di";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CVector3DIAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0xb);
}

glitch::io::CVector3DIAttribute::~CVector3DIAttribute()
{
}
