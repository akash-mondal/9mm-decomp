#include "glitch/io/CColorfAttribute.h"
#include "functions.h"
#include "globals.h"

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CColorfAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(6);
}

void glitch::io::CColorfAttribute::setFloat(float value)
{
    setInt(static_cast<int>(value));
}

const wchar_t *glitch::io::CColorfAttribute::getTypeString() const
{
    return L"colorf";
}

glitch::io::CColorfAttribute::~CColorfAttribute()
{
}
