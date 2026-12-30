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
