// Memberwise copies. The original compiler wrote them itself, for the vectors of these types.
#include "gameswf/fill_style.h"

gameswf::fill_style &gameswf::fill_style::operator=(const fill_style &other)
{
    m_unk_4 = other.m_unk_4;
    m_rgba = other.m_rgba;
    m_unk_C = other.m_unk_C;
    m_unk_24 = other.m_unk_24;
    m_unk_34 = other.m_unk_34;
    m_unk_38 = other.m_unk_38;
    m_unk_3C = other.m_unk_3C;
    return *this;
}
