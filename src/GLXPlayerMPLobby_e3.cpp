#include "game/GLXPlayerMPLobby.h"
#include "functions.h"
#include "globals.h"

bool GLXPlayerMPLobby::mpIsMaster()
{
    return m_unk_81;
}

bool GLXPlayerMPLobby::mpIsInRoom()
{
    return m_unk_60 >= 3;
}
