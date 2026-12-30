#include "game/GLXPlayerMPLobby.h"
#include "functions.h"
#include "globals.h"
#include "game/GLXPlayerSereverConfig.h"

void GLXPlayerMPLobby::mpSendCancelRankedGameRequest()
{
    mpSendLeaveLobby();
}

void GLXPlayerMPLobby::Init()
{
    m_connectionLobby = 0;
    m_unk_63 = 0xff;
    m_unk_64 = 0xff;
    m_unk_60 = 0;
    m_unk_61 = 10;
    m_unk_62 = 0;
    m_unk_4C = 0;
    m_unk_84 = 0x15;
    m_unk_78 = 0;
    m_unk_80 = 0;
    m_unk_48 = GLXPlayerSereverConfig::GetGgi();
    LoadConfig();
    m_unk_88 = -1;
}
