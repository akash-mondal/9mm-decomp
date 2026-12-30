#include "game/CLobbySkin.h"

void CLobbySkin::OnMPLeaveTeamSessionSuccess(DataPacket *)
{
    m_unk_10 = static_cast<LobbyState>(3);
    m_onlineState = static_cast<LobbyState>(3);
    m_unk_14 = 0;
}
