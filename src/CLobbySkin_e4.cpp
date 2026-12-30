#include "game/CLobbySkin.h"
#include "game/_ROOM_INFO.h"
#include "functions.h"
#include "globals.h"

void CLobbySkin::IsHandleEventRoomInfo(int value)
{
    m_unk_14 = 1;
    _ROOM_INFO *ROOM_INFO = m_unk_150[value];
    m__ROOM_INFO = ROOM_INFO;
    m_glxPlayerMPLobby->mpSendGetLobbyInfo(ROOM_INFO->m_unk_0, 1);
}
