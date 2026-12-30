#include "glitch/io/CBoolAttribute.h"
#include "functions.h"
#include "globals.h"

void glitch::io::CBoolAttribute::setBool(bool value)
{
    m_bool = value;
}

bool glitch::io::CBoolAttribute::getBool()
{
    return m_bool;
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CBoolAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(3);
}

void glitch::io::CBoolAttribute::setFloat(float value)
{
    m_bool = value != 0.0f;
}
