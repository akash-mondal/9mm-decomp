#include "game/_PLAYER_INFO.h"

_PLAYER_INFO::~_PLAYER_INFO()
{
    if (m_unk_0)
    {
        operator delete(reinterpret_cast<void *>(m_unk_0));
        m_unk_0 = 0;
    }
    if (m_unk_4)
    {
        operator delete(reinterpret_cast<void *>(m_unk_4));
        m_unk_4 = 0;
    }
    if (m_unk_C)
    {
        operator delete(reinterpret_cast<void *>(m_unk_C));
        m_unk_C = 0;
    }
    m_unk_8 = 0;
}
