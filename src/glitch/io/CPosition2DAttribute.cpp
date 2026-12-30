#include "glitch/io/CPosition2DAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CPosition2DAttribute::getTypeString() const
{
    return L"position";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CPosition2DAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0xd);
}

glitch::io::CPosition2DAttribute::~CPosition2DAttribute()
{
}
