#include "glitch/io/CUserPointerAttribute.h"
#include "functions.h"
#include "globals.h"

bool glitch::io::CUserPointerAttribute::getBool()
{
    return m_userPointer != 0;
}

int glitch::io::CUserPointerAttribute::getInt()
{
    return reinterpret_cast<int>(m_userPointer);
}

const wchar_t *glitch::io::CUserPointerAttribute::getTypeString() const
{
    return L"userPointer";
}

void *glitch::io::CUserPointerAttribute::getUserPointer()
{
    return m_userPointer;
}

void glitch::io::CUserPointerAttribute::setUserPointer(void *value)
{
    m_userPointer = value;
}

glitch::io::E_ATTRIBUTE_TYPE glitch::io::CUserPointerAttribute::getType() const
{
    return static_cast<glitch::io::E_ATTRIBUTE_TYPE>(0x1c);
}

glitch::io::CUserPointerAttribute::~CUserPointerAttribute()
{
}

void glitch::io::CUserPointerAttribute::setString(const char *value)
{
    sscanf(value, "0x%x", &m_userPointer);
}

void glitch::io::CUserPointerAttribute::getString(char *text)
{
    sprintf(text, "0x%x", m_userPointer);
}
