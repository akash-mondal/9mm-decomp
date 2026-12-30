#include "glitch/io/CLightAttribute.h"
#include "functions.h"
#include "globals.h"

void glitch::io::CLightAttribute::setString(const char *value)
{
}

const wchar_t *glitch::io::CLightAttribute::getTypeString() const
{
    return L"light";
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CLightAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x1b);
}

bool glitch::io::CLightAttribute::getBool()
{
    return m_light;
}

glitch::io::CLightAttribute::~CLightAttribute()
{
    if (m_videoDriver) {
        m_videoDriver->drop();
    }
}
