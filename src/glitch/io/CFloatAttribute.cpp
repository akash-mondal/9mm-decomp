#include "glitch/io/CFloatAttribute.h"
#include "functions.h"
#include "globals.h"

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CFloatAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(1);
}

void glitch::io::CFloatAttribute::setString(const char *value)
{
    float amount;
    glitch::core::fast_atof_move(value, *&amount);
    m_float = amount;
}

void glitch::io::CFloatAttribute::setFloat(float value)
{
    m_float = value;
}
