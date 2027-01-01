// _SPECTATOR_LIST.cpp: from the header of the lobby
#define COPIES_OF_HEADER_BODIES // the functions named here stand in the header; this file carries their copies: _SPECTATOR_LIST::~_SPECTATOR_LIST, _SPECTATOR_LIST::_SPECTATOR_LIST
#include "game/_SPECTATOR_LIST.h"

void _SPECTATOR_LIST::PopFront()
{
    delete m_unk_0.front();
    m_unk_0.pop_front();
}
