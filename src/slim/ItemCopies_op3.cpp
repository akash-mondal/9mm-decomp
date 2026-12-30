// Memberwise copies. The original compiler wrote them itself, for the vectors of these types.
#include "game/channel.h"
#include "game/item.h"

channel::channel(const channel &other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4), m_unk_8(other.m_unk_8), m_unk_C(other.m_unk_C)
{
}
