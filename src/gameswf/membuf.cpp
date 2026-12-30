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
