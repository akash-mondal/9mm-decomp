#include "glitch/core/SSharedString.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "functions.h"
#include "globals.h"

glitch::core::SSharedString &glitch::core::SSharedString::operator=(const char *text)
{
    glitch::core::detail::SSharedStringHeapEntry::SData *data = reinterpret_cast<glitch::core::detail::SSharedStringHeapEntry::SData *>(glitch::core::detail::SSharedStringHeapEntry::SData::get(text, 1));
    if (data) {
        data->m_unk_0 = data->m_unk_0 + 1;
    }
    glitch::core::detail::SSharedStringHeapEntry::SData *data2 = m_data;
    m_data = data;
    if (!data2) {
        return *this;
    }
    int number = data2->m_unk_0 - 1;
    data2->m_unk_0 = number;
    if (!number) {
        glitch::core::detail::SSharedStringHeapEntry::SData::release(data2);
        return *this;
    }
    return *this;
}
