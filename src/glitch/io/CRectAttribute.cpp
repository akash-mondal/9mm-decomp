#include "glitch/io/CRectAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CRectAttribute::getTypeString() const
{
    return L"rect";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CRectAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0xe);
}

glitch::io::CRectAttribute::~CRectAttribute()
{
}
