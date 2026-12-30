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

void CLobbySkin::OnMPStartGameAsTeamSessionSuccess()
{
    m_unk_14 = 2;
}

void CLobbySkin::IsHandleEventFilterRoom_NameWithGameCenter(char *text)
{
    IsHandleEventFilterRoom_Name(text);
}

void CLobbySkin::IshandleEventLaunch()
{
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendLaunchLobbyGame();
}

void CLobbySkin::IsHandleEventAutoMatchCancel()
{
    m_unk_22C = 0;
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendCancelAutoMatchRequest();
}

void CLobbySkin::IsHandleEventJoinRoomWithGameCenter(int value, unsigned char value2, char *text)
{
    IsHandleEventJoinRoom(value, value2, text);
}

void CLobbySkin::SetOnlineState(LobbyState lobbyState, LobbyState lobbyState2)
{
    reinterpret_cast<unsigned int *>(this)[4] = lobbyState2;
    reinterpret_cast<unsigned int *>(this)[3] = lobbyState;
    m_unk_14 = 0;
}
