#include "glitch/io/CMatrixAttribute.h"
#include "functions.h"
#include "globals.h"

const wchar_t *glitch::io::CMatrixAttribute::getTypeString() const
{
    return L"matrix";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CMatrixAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0xf);
}

glitch::io::CMatrixAttribute::~CMatrixAttribute()
{
}
