#include "glitch/io/CStringAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CStringAttribute::getTypeString() const
{
    return L"string";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CStringAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(2);
}

glitch::io::CStringAttribute::~CStringAttribute()
{
}
