#include "gameswf/membuf.h"
#include "functions.h"
#include "globals.h"

int gameswf::membuf::capacity(int value)
{
    if (value) {
        return (value + 0xffU) & 0xffffff00;
    }
    return 0x100;
}

gameswf::membuf::membuf()
{
    m_unk_0 = 0;
    m_unk_4 = 0;
    m_unk_8 = 0;
    m_unk_C = 0;
}

gameswf::membuf::~membuf()
{
    if (!m_unk_C && m_unk_4) {
        gameswf::free_internal(m_unk_8, m_unk_4);
    }
    m_unk_8 = 0;
}

void gameswf::membuf::reserve(int new_capacity)
{
    if (!m_unk_8) {
        m_unk_8 = const_cast<char *>(gameswf::malloc_internal(static_cast<unsigned long>(new_capacity), swf::MEM_HINT_0));
    } else if (new_capacity > m_unk_4) {
        m_unk_8 = const_cast<char *>(gameswf::realloc_internal(m_unk_8, static_cast<unsigned long>(new_capacity),
                                                               static_cast<unsigned long>(m_unk_4), swf::MEM_HINT_0));
    }
    m_unk_4 = new_capacity;
}
