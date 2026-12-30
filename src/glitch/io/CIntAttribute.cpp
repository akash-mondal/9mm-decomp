#include "glitch/io/CIntAttribute.h"
#include "functions.h"
#include "globals.h"

void glitch::io::CIntAttribute::setString(const char *value)
{
    m_int = atoi(value);
}

void glitch::io::CIntAttribute::setFloat(float value)
{
    m_int = static_cast<int>(value);
}

float glitch::io::CIntAttribute::getFloat()
{
    return static_cast<float>(m_int);
}

int glitch::io::CIntAttribute::getInt()
{
    return m_int;
}
