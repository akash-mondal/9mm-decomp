// _SPECTATOR_LIST.cpp: from the header of the lobby
#include "game/_SPECTATOR_LIST.h"

void _SPECTATOR_LIST::PopFront()
{
    delete m_unk_0.front();
    m_unk_0.pop_front();
}

_SPECTATOR_LIST::_SPECTATOR_LIST()
{
    m_unk_0.clear();
}

_SPECTATOR_LIST::~_SPECTATOR_LIST()
{
    if (!m_unk_0.empty())
        PopFront();
}
