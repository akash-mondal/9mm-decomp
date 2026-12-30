#include "glitch/io/CBinaryAttribute.h"
#include "functions.h"
#include "globals.h"

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CBinaryAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x19);
}

const wchar_t *glitch::io::CBinaryAttribute::getTypeString() const
{
    return L"binary";
}

glitch::io::CBinaryAttribute::~CBinaryAttribute()
{
}
