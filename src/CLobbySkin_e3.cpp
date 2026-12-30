#include "game/CLobbySkin.h"
#include "game/DataPacket.h"
#include "game/GLXPlayerMPLobby.h"
#include "game/_ROOM_INFO.h"

extern "C" {
char *XP_API_STRNEW(const char *);
int XP_API_GET_TIME();
}

struct CLobbyRoomEntry {
    char *m_unk_0;
    char *m_unk_4;
    unsigned char m_unk_8;
    char *m_unk_C;
    unsigned char m_unk_10;
};

void CLobbySkin::OnMPSetParamSuccess(int parameter)
{
    if (m_onlineState == LOBBY_STATE_15) {
        m_unk_14 = 2;
        if (m_unk_168->m_unk_C) {
            delete m_unk_168->m_unk_C;
            m_unk_168->m_unk_C = 0;
        }
        m_unk_168->m_unk_C = XP_API_STRNEW(m_unk_160);
        return;
    }

    if (m_onlineState == LOBBY_STATE_14) {
        m_unk_14 = 2;
        if (m__ROOM_INFO->m_unk_20) {
            delete m__ROOM_INFO->m_unk_20;
            m__ROOM_INFO->m_unk_20 = 0;
        }
        m__ROOM_INFO->m_unk_20 = XP_API_STRNEW(m_unk_15C);
        return;
    }

    if (m_onlineState == LOBBY_STATE_16) {
        m_unk_14 = 2;
        if (parameter == 0x28)
            m_unk_168->m_unk_8 = 3;
    }
}

void CLobbySkin::OnMPLeaveSessionSuccess()
{
    if (m_onlineState != LOBBY_STATE_18)
        return;

    m_unk_14 = 2;
    if (m_unk_190 == 0x20)
        IsHandleEventLeaveTeam();
    m_unk_190 = 0;
}

void CLobbySkin::OnMPGetPlayerCounterSuccess(DataPacket *packet)
{
    if (m_onlineState != LOBBY_STATE_2)
        return;

    m_unk_14 = 2;
    if (!packet)
        return;

    packet->getInt(m_unk_1C);
    packet->getInt(m_unk_18);
    packet->getInt(m_unk_24);
    packet->getInt(m_unk_20);
}

void CLobbySkin::Update()
{
    GLXPlayerMPLobby *lobby = m_glxPlayerMPLobby;
    if (!lobby || m_onlineState == LOBBY_STATE_27)
        return;
    if (m_unk_14 != 1 && !lobby->m_unk_60 && !m_unk_234)
        return;

    lobby->Update();
    if (m_unk_228) {
        int elapsed = static_cast<int>(
            static_cast<unsigned int>(XP_API_GET_TIME()) - static_cast<unsigned int>(m_unk_228));
        if (elapsed > 30000) {
            m_unk_148 = 0x4080;
            m_unk_14 = 3;
        }
    }
}

void CLobbySkin::OnMPPushUserJoinSessionSuccess(DataPacket *packet)
{
    if (m_onlineState == LOBBY_STATE_25)
        SetTeamList(packet, 1);
}

void CLobbySkin::OnMPAutoMatchRequesetCancel()
{
    if (m_onlineState == LOBBY_STATE_9)
        m_unk_14 = 2;
}

void CLobbySkin::OnMPAutoMatchRequeset(int result)
{
    if (m_onlineState != LOBBY_STATE_8)
        return;

    if (!result) {
        m_unk_14 = 2;
        m_unk_22C = 2;
    } else if (result == 0x4031) {
        m_unk_22C = 1;
    }
}

void CLobbySkin::OnMPStartGameSuccess(DataPacket *)
{
    if (m_onlineState == LOBBY_STATE_19) {
        m_unk_228 = XP_API_GET_TIME();
        m_unk_14 = 2;
    }
}

void CLobbySkin::OnMPEstablishConnectionSuccess()
{
    if (m_unk_234) {
        if (m_unk_8 == 0)
            IsHandleEventLgoin(1);
        else if (m_unk_8 == 1)
            IsHandleEventLgoinWithGameCenter(1);
        return;
    }

    if (m_onlineState != LOBBY_STATE_0)
        return;

    m_unk_10 = LOBBY_STATE_27;
    m_onlineState = LOBBY_STATE_1;
    m_unk_14 = 0;
    if (m_unk_8 == 0)
        IsHandleEventLgoin(0);
    else if (m_unk_8 == 1)
        IsHandleEventLgoinWithGameCenter(0);
}

void CLobbySkin::IsHandleEventBack(bool back)
{
    if (m_unk_148 != 0x4080 || m_unk_234) {
        if (IsLobbyError() != 2) {
            if (IsLobbyError() == 1) {
                m_unk_10 = LOBBY_STATE_27;
                m_unk_190 = 0;
            }
            if (back || m_unk_10 == LOBBY_STATE_27)
                Disconnect();
            m_unk_148 = 0;
            LobbyState returnState = m_unk_10;
            m_unk_10 = LOBBY_STATE_27;
            m_onlineState = returnState;
            m_unk_14 = 0;
            return;
        }
    }

    m_unk_148 = 0;
    m_unk_10 = LOBBY_STATE_3;
    m_onlineState = LOBBY_STATE_18;
    m_unk_14 = 0;
    IsHandleEventLeaveRoom();
}

void CLobbySkin::IsHandleEventRejoinRoom(int parameter)
{
    if (m_unk_224) {
        m_unk_10 = LOBBY_STATE_27;
        m_onlineState = LOBBY_STATE_21;
        m_unk_14 = 0;
    }
    if (!m_unk_234 || m_unk_224)
        m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendRejoinLobby(parameter);
}

void CLobbySkin::OnMPCreateSessionSuccess(DataPacket *packet)
{
    if (m_onlineState != LOBBY_STATE_4)
        return;

    m_unk_10 = LOBBY_STATE_3;
    m_onlineState = LOBBY_STATE_13;
    m_unk_14 = 0;
    if (!(m_unk_190 & 0x20))
        m_unk_190 = 1;
    m_unk_16C = 0;

    CLobbyRoomEntry *entry = new CLobbyRoomEntry;
    entry->m_unk_0 = 0;
    entry->m_unk_4 = 0;
    entry->m_unk_C = 0;
    entry->m_unk_8 = 0;
    entry->m_unk_10 = 0xff;
    m_unk_164[m_unk_16C] = entry;

    m_unk_164[m_unk_16C]->m_unk_0 = XP_API_STRNEW(&m_unk_AC);
    m_unk_164[m_unk_16C]->m_unk_4 = XP_API_STRNEW(&m_unk_BC);
    m_unk_164[m_unk_16C]->m_unk_8 = 2;
    if (m_unk_190 & 0x20)
        m_unk_164[m_unk_16C]->m_unk_10 = 0;
    if (m_unk_160)
        m_unk_164[m_unk_16C]->m_unk_C = XP_API_STRNEW(m_unk_160);
    m_unk_168 = m_unk_164[m_unk_16C];

    packet->getInt(m__ROOM_INFO->m_unk_0);
    ++m_unk_16C;
}

void CLobbySkin::OnMPPushTeamGameRoomSessionSuccess(DataPacket *packet)
{
    SetCurrentRoom(packet);
    m_unk_10 = LOBBY_STATE_3;
    m_onlineState = LOBBY_STATE_12;
    m_unk_14 = 1;
}

void CLobbySkin::OnMPLeaveTeamSessionSuccess(DataPacket *)
{
    m_unk_10 = LOBBY_STATE_3;
    m_onlineState = LOBBY_STATE_3;
    m_unk_14 = 0;
}
