#include "game/CLobbySkin.h"
#include "game/DataPacket.h"
#include "game/GLXPlayerMPLobby.h"
#include "game/_PLAYER_INFO.h"
#include "game/_ROOM_INFO.h"

extern "C" {
int XP_API_STRCMP(const char *, const char *);
void XP_API_STRCPY(char *, const char *);
void XP_API_MEMSET(void *, int, unsigned int);
char *XP_API_STRNEW(const char *);
int XP_API_GET_TIME();
void XP_DEBUG_OUT(const char *, ...);
}

const char *CLobbySkin::ShowErrorMSG()
{
    switch (m_unk_148) {
    case 0x29:
        return "Request Time Out";
    case 0x4001:
        return "Undefined parameter value in respone";
    case 0x400e:
    case 0x402e:
        return "This room is full or locked";
    case 0x400f:
    case 0x4016:
    case 0x4028:
    case 0x402a:
    case 0x4030:
        return "This room has been destroyed";
    case 0x4013:
    case 0x4014:
    case 0x402b:
    case 0x402d:
    case 0x402f:
    case 0x4032:
    case -2:
        return "Lost the connect, please login again";
    case 0x4017:
    case 0x4018:
        return "Undefined parameter value in respone";
    case 0x4019:
    case 0x4023:
        return "This function is provide for master";
    case 0x4020:
        return "Wait a moment, not all player ready";
    case 0x4021:
    case 0x4080:
        return "Failed when launch game";
    case 0x4022:
    case 0x4025:
        return "First you must join into a room";
    case 0x4026:
        return "This function is provide for player";
    case 0x4029:
        return "Failed when create room ";
    case 0x4050:
        return "The same account is logined, occupied by other";
    case 0x4052:
        return "This team not exist";
    case 0x4053:
        return "This team is full";
    case 0x4054:
        return "You are not team lead";
    case 0x4055:
        return "This team is offline.";
    case 0x4056:
        return " Your game client version is too low.";
    case 0x4081:
        return "Invalid game client version.";
    default:
        return "unknow error message.";
    }
}

void CLobbySkin::OnMPLoginSuccess(DataPacket *packet)
{
    if (m_unk_234) {
        if (!packet || m_onlineState == LOBBY_STATE_27)
            return;
        if (m_unk_190 != 4) {
            if (m_onlineState == LOBBY_STATE_13 || m_onlineState == LOBBY_STATE_20) {
                if (m_unk_224)
                    IsHandleEventRejoinRoom(0);
                else
                    IsHandleEventRejoinRoom(1);
                return;
            }
            if (m_onlineState != LOBBY_STATE_3 && m_onlineState != LOBBY_STATE_10 &&
                m_onlineState != LOBBY_STATE_25 && m_onlineState != LOBBY_STATE_11) {
                m_unk_10 = LOBBY_STATE_27;
                m_onlineState = LOBBY_STATE_27;
                m_unk_14 = 0;
            }
        }
        m_unk_234 = false;
        m_unk_230 = 0;
        return;
    }

    if (m_onlineState != LOBBY_STATE_1)
        return;
    if (packet) {
        m_unk_230 = 0;

        short length = 0;
        char *name = 0;
        packet->getShortLenString(name, length);
        if (static_cast<unsigned short>(length - 1) <= 0xe) {
            XP_API_MEMSET(&m_unk_AC, 0, 0x10);
            XP_API_STRCPY(&m_unk_AC, name);
            if (name) {
                delete name;
                name = 0;
            }

            char *otherName = 0;
            length = 0;
            packet->getShortLenString(otherName, length);
            if (static_cast<unsigned short>(length - 1) <= 0xe) {
                XP_API_MEMSET(&m_unk_BC, 0, 0x10);
                XP_API_STRCPY(&m_unk_BC, otherName);
                if (otherName) {
                    delete otherName;
                    otherName = 0;
                }
                m_unk_14 = 2;
                return;
            }
        }
    }
    m_unk_14 = 3;
}

void CLobbySkin::OnMPNetworkError(int errorID)
{
    XP_DEBUG_OUT("CLobbySkin::OnMPNetworkError m_OnlineSubState = %d\n", m_unk_14);
    XP_DEBUG_OUT("CLobbySkin::OnMPNetworkError m_LobbyState = %d\n", m_onlineState);
    XP_DEBUG_OUT("CLobbySkin::OnMPNetworkError m_errorID = %d\n", errorID);

    if (m_unk_14 != 1 && m_unk_14 != 3 &&
        m_onlineState != LOBBY_STATE_26 && m_onlineState != LOBBY_STATE_19 &&
        m_onlineState != LOBBY_STATE_27 && m_onlineState != LOBBY_STATE_8 &&
        m_unk_148 != 0x4050 && m_unk_148 != 0x32) {
        if (!m_unk_230)
            m_unk_230 = XP_API_GET_TIME();
        if (m_unk_234) {
            const int retryDelay = m_onlineState != LOBBY_STATE_20 ? 60000 : 120000;
            if (XP_API_GET_TIME() - m_unk_230 > retryDelay) {
                m_unk_234 = false;
            } else if (m_unk_234) {
                XP_DEBUG_OUT("CLobbySkin::OnMPNetworkError second connect error: %d\n", errorID);
                if (m_glxPlayerMPLobby)
                    m_glxPlayerMPLobby->mpDisconnect();
                IsHandleEventConnect();
            }
        }
    }

    if (m_unk_234) {
        if (m_unk_14 != 1)
            return;
        XP_DEBUG_OUT("CLobbySkin::OnMPNetworkError cancel second connect\n");
        m_unk_234 = false;
    }

    if ((m_onlineState == LOBBY_STATE_19 && m_unk_14 == 2) ||
        m_onlineState == LOBBY_STATE_20)
        return;

    m_unk_14 = 3;
    if (m_unk_148 != 0x4050)
        m_unk_148 = errorID;
    m_glxPlayerMPLobby->mpDisconnect();
}

void CLobbySkin::IsHandleEventJoinRankedGame(char *name, char *otherName, RankedGameMode rankedMode)
{
    m_unk_14 = 1;

    _ROOM_INFO **slot = &m_unk_150[m_unk_158];
    _ROOM_INFO *room = new _ROOM_INFO;
    room->m_unk_C = 1;
    room->m_unk_D = 0;
    room->m_unk_E = 0xc;
    room->m_unk_1C = 0;
    room->m_unk_10 = -1;
    room->m_unk_0 = -1;
    room->m_unk_4 = 0;
    room->m_unk_8 = 0;
    room->m_unk_20 = 0;
    *slot = room;
    m__ROOM_INFO = m_unk_150[m_unk_158];
    m__ROOM_INFO->m_unk_E = rankedMode != 1 ? 4 : 2;

    if (m_unk_15C) {
        delete m_unk_15C;
        m_unk_15C = 0;
    }
    if (name)
        m_unk_15C = XP_API_STRNEW(name);

    if (m_unk_160) {
        delete m_unk_160;
        m_unk_160 = 0;
    }
    if (otherName)
        m_unk_160 = XP_API_STRNEW(otherName);

    if (m__ROOM_INFO->m_unk_20) {
        delete m__ROOM_INFO->m_unk_20;
        m__ROOM_INFO->m_unk_20 = 0;
    }
    if (name) {
        _ROOM_INFO *currentRoom = m__ROOM_INFO;
        currentRoom->m_unk_20 = XP_API_STRNEW(name);
    }

    ++m_unk_158;

    int otherNameLength = 0;
    if (otherName)
        otherNameLength = static_cast<int>(strlen(otherName));
    int nameLength = 0;
    if (name)
        nameLength = static_cast<int>(strlen(name));
    m_glxPlayerMPLobby->mpSendJoinRankedGameRequest(name, nameLength, otherName, otherNameLength, rankedMode);
}

void CLobbySkin::OnMPPushLeaveTeamSessionSuccess(DataPacket *packet)
{
    short length;
    char *name;
    char *otherName;
    unsigned char ignoredByte;
    char *blob;
    length = 0;
    name = 0;
    packet->getShortLenString(name, length);

    int index = 0;
    while (index < m_unk_174) {
        if (XP_API_STRCMP(name, m_unk_170[index]->m_unk_0) == 0) {
            _PLAYER_INFO *player = m_unk_170[index];
            if (player) {
                delete player;
                m_unk_170[index] = 0;
            }
            --m_unk_174;
            m_unk_170[index] = m_unk_170[m_unk_174];
            m_unk_170[m_unk_174] = 0;
            break;
        }
        ++index;
    }

    if (name) {
        delete name;
        name = 0;
    }

    otherName = 0;
    packet->getShortLenString(otherName, length);
    if (otherName) {
        delete otherName;
        otherName = 0;
    }

    ignoredByte = 0;
    packet->getByte(ignoredByte);

    blob = 0;
    packet->getBlob(blob, length);
    if (blob) {
        delete blob;
        blob = 0;
    }

    if (!m_unk_174) {
        m_unk_10 = LOBBY_STATE_3;
        m_onlineState = LOBBY_STATE_3;
        m_unk_14 = 0;
    }
}

void CLobbySkin::OnMPListSessionSuccess(DataPacket *packet, LobbyVersion version)
{
    if (m_onlineState != LOBBY_STATE_5 && m_onlineState != LOBBY_STATE_6 &&
        m_onlineState != LOBBY_STATE_7)
        return;

    m_unk_14 = 2;

    int roomCount = 0;
    packet->getInt(roomCount);
    m_unk_158 = roomCount;

    if ((m_unk_8 == 1 && roomCount > 0) || m_unk_8 == 0) {
        m_unk_10 = LOBBY_STATE_3;
        m_onlineState = LOBBY_STATE_10;
        m_unk_14 = 0;
    }

    if (m_unk_158 <= 0)
        return;

    for (int index = 0; index < m_unk_158; ++index) {
        short length = 0;
        _ROOM_INFO **slot = m_unk_150 + index;
        _ROOM_INFO *oldRoom = *slot;
        if (oldRoom) {
            delete oldRoom;
            *slot = 0;
        }

        _ROOM_INFO *room = new _ROOM_INFO;
        room->m_unk_C = 1;
        room->m_unk_D = 0;
        room->m_unk_E = 0xc;
        room->m_unk_1C = 0;
        room->m_unk_10 = -1;
        room->m_unk_0 = -1;
        room->m_unk_4 = 0;
        room->m_unk_8 = 0;
        room->m_unk_20 = 0;
        *slot = room;

        packet->getInt(room->m_unk_0);
        packet->getShortLenString((*slot)->m_unk_4, length);
        packet->getShortLenString((*slot)->m_unk_8, length);
        packet->getByte((*slot)->m_unk_E);
        packet->getByte((*slot)->m_unk_1C);
        packet->getByte((*slot)->m_unk_C);
        packet->getByte((*slot)->m_unk_D);
        packet->getInt((*slot)->m_unk_14);
        packet->getInt((*slot)->m_unk_18);
        if (version > 0) {
            packet->getBlob((*slot)->m_unk_20, length);
            if (version != 1)
                packet->getInt((*slot)->m_unk_10);
        }
    }
}

