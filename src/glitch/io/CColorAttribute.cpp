#include "glitch/io/CColorAttribute.h"
#include "functions.h"
#include "globals.h"

void glitch::io::CColorAttribute::setFloat(float value)
{
    setInt(static_cast<int>(value));
}

const wchar_t *glitch::io::CColorAttribute::getTypeString() const
{
    return L"color";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CColorAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(5);
}

glitch::io::CColorAttribute::~CColorAttribute()
{
}
