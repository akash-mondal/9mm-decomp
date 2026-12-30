#include "glitch/io/CEnumAttribute.h"
#include "functions.h"
#include "globals.h"

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CEnumAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(4);
}

float glitch::io::CEnumAttribute::getFloat()
{
    return static_cast<float>(getInt());
}
