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

bool GLXPlayerMPLobby::mpIsInGame()
{
    return m_unk_60 >= 5;
}

bool GLXPlayerMPLobby::mpIsInSession()
{
    return m_unk_60 >= 3;
}
