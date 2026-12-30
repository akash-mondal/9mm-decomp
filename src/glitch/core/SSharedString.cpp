#include "glitch/core/SSharedString.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "functions.h"
#include "globals.h"

glitch::core::SSharedString &glitch::core::SSharedString::operator=(const char *text)
{
    m_data = glitch::core::detail::SSharedStringHeapEntry::SData::get(text, true);
    return *this;
}
