#include "game/CLobbySkin.h"
#include "functions.h"
#include "globals.h"

void CLobbySkin::OnMPStartGameAsSingleSessionSuccess()
{
    m_unk_14 = 2;
}

void CLobbySkin::IsHandleEventJoinTeam(char *text, char *text2, int value)
{
    m_unk_14 = 1;
    m_unk_190 = 0x20;
    m_glxPlayerMPLobby->mpSendJoinTeam(text, text2, value);
}
