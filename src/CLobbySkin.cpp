#include "glitch/ps/PSConstants.h"
// CLobbySkin.cpp
#include "game/CLobbySkin.h"

#include "game/CLobbyParameterAndQuery.h"
#include "game/DataPacket.h"
#include "game/GLXPlayerMPLobby.h"
#include "game/_FRIEND_LIST.h"
#include "game/_GAME_CENTER_USER_INFO.h"
#include "game/_PLAYER_INFO.h"
#include "game/_ROOM_INFO.h"
#include "game/_SPECTATOR_LIST.h"
#include <cstring>
#include <list>
#include <map>
#include <string>

#define SAFE_DELETE(object) \
    if (object) {           \
        delete object;      \
        object = 0;         \
    }

extern "C" {
int XP_API_GET_TIME();
void XP_API_MEMCPY(void *, const void *, int);
void XP_API_MEMSET(void *, int, unsigned int);
int XP_API_STRCMP(const char *, const char *);
char *XP_API_STRCPY(char *, const char *);
int XP_API_STRLEN(const char *);
char *XP_API_STRNEW(const char *);
void XP_DEBUG_OUT(const char *, ...);
}

namespace {

enum { MAX_ROOMS = 50, MAX_PLAYERS = 12, ADDRESS_LENGTH = 128 };

enum { SUBSTATE_IDLE = 0, SUBSTATE_WAITING = 1, SUBSTATE_DONE = 2, SUBSTATE_ERROR = 3 };

enum { PLAYER_STATUS_IN_ROOM = 2, PLAYER_STATUS_READY = 3, PLAYER_STATUS_SPECTATOR = 4 };

enum {
    ENTERED_AS_MASTER = 0x01,
    ENTERED_AS_GUEST = 0x02,
    ENTERED_BY_AUTO_MATCH = 0x04,
    ENTERED_PREDEFINED_ROOM = 0x08,
    ENTERED_RANKED_GAME = 0x10,
    ENTERED_AS_TEAM = 0x20
};

enum {
    MESSAGE_SPECTATOR_JOINED = 0x11,
    MESSAGE_PLAYER_JOINED = 0x12,
    MESSAGE_PLAYER_LEFT = 0x15,
    MESSAGE_PLAYER_KICKED = 0x20,
    MESSAGE_ROOM_PARAMETER = 0x23,
    MESSAGE_PLAYER_PARAMETER = 0x26,
    MESSAGE_PLAYER_STATUS = 0x29,
    MESSAGE_GAME_LAUNCHED = 0x2C,
    MESSAGE_PLAYER_REJOINED = 0x2F,
    MESSAGE_SERVER_ADDRESS = 0x32,
    MESSAGE_AUTO_MATCHED = 0x4C,
    MESSAGE_SAME_ACCOUNT = 0x50
};

enum { ERROR_CONNECTION_LOST = -2, ERROR_SAME_ACCOUNT = 0x4050, ERROR_LAUNCH_FAILED = 0x4080 };

}

const char *CLobbySkin::ShowErrorMSG()
{
    switch (m_unk_148) {
    case 0x4081:
        return "Invalid game client version.";
    default:
        return "unknow error message.";
    case 0x4001:
    case 0x4017:
    case 0x4018:
        return "Undefined parameter value in respone";
    case 0x400E:
    case 0x402E:
        return "This room is full or locked";
    case 0x4013:
    case 0x4014:
    case 0x402B:
    case 0x402D:
    case 0x402F:
    case 0x4032:
    case -2:
        return "Lost the connect, please login again";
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
    case 0x400F:
    case 0x4016:
    case 0x4028:
    case 0x402A:
    case 0x4030:
        return "This room has been destroyed";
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
    case 0x29:
        return "Request Time Out";
    case 0x4056:
        return " Your game client version is too low.";
    }
}

void CLobbySkin::JoinUserOnGameLanuched(_PLAYER_INFO *PLAYER_INFO)
{
}

void CLobbySkin::IsHandleEventCreatRoom(
    CLobbyParameterAndQuery *parameterAndQuery,
    char *name,
    char *otherName)
{
    m_unk_14 = 1;

    SAFE_DELETE(m_unk_160);
    if (otherName)
        m_unk_160 = XP_API_STRNEW(otherName);

    SAFE_DELETE(m__ROOM_INFO->m_unk_20);
    if (name) {
        _ROOM_INFO *room = m__ROOM_INFO;
        room->m_unk_20 = XP_API_STRNEW(name);
    }

    if (m_unk_14C == "0.0.0")
        m_unk_14C = "";

    m_glxPlayerMPLobby->mpSendCreateLobby(
        &m_unk_AC,
        m__ROOM_INFO->m_unk_C,
        m__ROOM_INFO->m_unk_D,
        m__ROOM_INFO->m_unk_E,
        m__ROOM_INFO->m_unk_20,
        XP_API_STRLEN(m__ROOM_INFO->m_unk_20),
        m_unk_160,
        m_unk_160 ? XP_API_STRLEN(m_unk_160) : 0,
        parameterAndQuery,
        m_unk_14C);
}

void CLobbySkin::IsHandleEventCreatRoomWithGameCenter(
    CLobbyParameterAndQuery *parameterAndQuery,
    char *name,
    char *otherName,
    _GAME_CENTER_USER_INFO **gameCenterUsers,
    int gameCenterUserCount)
{
    m_unk_14 = 1;

    SAFE_DELETE(m_unk_160);
    if (otherName)
        m_unk_160 = XP_API_STRNEW(otherName);

    SAFE_DELETE(m__ROOM_INFO->m_unk_20);
    if (name) {
        _ROOM_INFO *room = m__ROOM_INFO;
        room->m_unk_20 = XP_API_STRNEW(name);
    }

    std::list<std::string> userNames;
    for (int i = 0; i < gameCenterUserCount; ++i)
        userNames.push_back(gameCenterUsers[i]->m_unk_0);

    m_glxPlayerMPLobby->mpSendCreateLobbyWithGameCenter(
        &m_unk_AC,
        m__ROOM_INFO->m_unk_C,
        m__ROOM_INFO->m_unk_D,
        m__ROOM_INFO->m_unk_E,
        m__ROOM_INFO->m_unk_20,
        XP_API_STRLEN(m__ROOM_INFO->m_unk_20),
        m_unk_160,
        m_unk_160 ? XP_API_STRLEN(m_unk_160) : 0,
        parameterAndQuery,
        userNames,
        "1.1.7");
}

void CLobbySkin::IsHandleEventLgoinWithGameCenter(unsigned char reconnect)
{
    if (!m_unk_234)
        m_unk_14 = SUBSTATE_WAITING;
    m_glxPlayerMPLobby->mpSendLobbyLoginWithGameCenter(m_unk_140, &m_unk_DC, XP_API_STRLEN(&m_unk_DC), reconnect, 1, &m_unk_AC, &m_unk_BC, "1.1.7");
}

void CLobbySkin::IsHandleEventCreateTeam(short size, char *teamParameter, int teamParameterLength, char *playerParameter, int playerParameterLength)
{
    m_unk_14 = SUBSTATE_WAITING;
    m_unk_190 = ENTERED_AS_TEAM;
    SAFE_DELETE(m_unk_160);
    if (playerParameter)
        m_unk_160 = XP_API_STRNEW(playerParameter);
    if (m_unk_14C == "0.0.0")
        m_unk_14C = "";
    m_glxPlayerMPLobby->mpSendCreateTeam(size, m_unk_14C, teamParameter, teamParameterLength, playerParameter, playerParameterLength);
}

void CLobbySkin::OnMPCreateTeamSessionSuccess(DataPacket *packet)
{
    int error;
    packet->getInt(error);
    char *name = 0;
    short length;
    packet->getShortLenString(name, length);
    std::string teamName(name);
    SAFE_DELETE(name);

    m_unk_174 = 0;
    SAFE_DELETE(m_unk_170[m_unk_174]);
    m_unk_170[m_unk_174] = new _PLAYER_INFO;
    m_unk_170[m_unk_174]->m_unk_0 = XP_API_STRNEW(&m_unk_AC);
    m_unk_170[m_unk_174]->m_unk_4 = XP_API_STRNEW(&m_unk_BC);
    m_unk_170[m_unk_174]->m_unk_C = XP_API_STRNEW(m_unk_160);
    m_unk_168 = m_unk_170[m_unk_174];
    ++m_unk_174;
    SetOnlineState(static_cast<LobbyState>(0x19), static_cast<LobbyState>(3));
    m_unk_190 |= ENTERED_AS_MASTER;
}

void CLobbySkin::IsHandleEventLgoin(unsigned char reconnect)
{
    if (!m_unk_234)
        m_unk_14 = SUBSTATE_WAITING;
    m_glxPlayerMPLobby->mpSendLobbyLogin(m_unk_140, &m_unk_DC, XP_API_STRLEN(&m_unk_DC), reconnect, m_unk_14C);
}

CLobbySkin::CLobbySkin(_FRIEND_LIST &friends, char *gameName, char *server, int product, int language, std::string version)
    : m_onlineState(static_cast<LobbyState>(0x1B))
    , m_unk_10(static_cast<LobbyState>(0x1B))
    , m_unk_14(SUBSTATE_IDLE)
    , m_glxPlayerMPLobby(0)
    , m_unk_44(0)
    , m_unk_140(product)
    , m_unk_144(language)
    , m_unk_148(0)
    , m_unk_14C(version)
    , m__ROOM_INFO(0)
    , m_unk_158(0)
    , m_unk_15C(0)
    , m_unk_160(0)
    , m_unk_168(0)
    , m_unk_16C(0)
    , m_unk_190(0)
    , m_unk_220(0)
    , m_unk_222(0)
    , m_unk_224(false)
    , m_unk_228(0)
    , m_unk_230(-1)
    , m_unk_234(false)
{
    m_unk_8 = 0;
    m_unk_18 = 0;
    m_unk_1C = 0;
    m_unk_20 = 0;
    m_unk_24 = 0;
    m__FRIEND_LIST = friends;
    XP_API_MEMSET(&m_unk_48, 0, 100);
    XP_API_STRCPY(&m_unk_48, gameName);
    XP_API_MEMSET(&m_unk_AC, 0, 16);
    XP_API_MEMSET(&m_unk_BC, 0, 16);
    XP_API_MEMSET(&m_unk_DC, 0, 100);
    XP_API_STRCPY(&m_unk_DC, server);

    m_unk_150 = new _ROOM_INFO *[MAX_ROOMS];
    for (int i = 0; i < MAX_ROOMS; ++i)
        m_unk_150[i] = 0;
    m_unk_164 = new _PLAYER_INFO *[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; ++i)
        m_unk_164[i] = 0;
    m_unk_170 = new _PLAYER_INFO *[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; ++i)
        m_unk_170[i] = 0;
    XP_API_MEMSET(pad_1A0, 0, sizeof(pad_1A0));
}

CLobbySkin::~CLobbySkin()
{
    if (m_unk_150) {
        for (int i = 0; i < MAX_ROOMS; ++i) {
            SAFE_DELETE(m_unk_150[i]);
        }
        SAFE_DELETE(m_unk_150);
    }
    if (m_unk_164) {
        for (int i = 0; i < MAX_PLAYERS; ++i) {
            SAFE_DELETE(m_unk_164[i]);
        }
        SAFE_DELETE(m_unk_164);
    }
    if (m_unk_170) {
        for (int i = 0; i < MAX_PLAYERS; ++i) {
            SAFE_DELETE(m_unk_170[i]);
        }
        SAFE_DELETE(m_unk_170);
    }
    Disconnect();
    SAFE_DELETE(m_unk_15C);
    SAFE_DELETE(m_unk_160);
}

static inline bool HasFreeSlot(const _ROOM_INFO *room, int count)
{
    return count < room->m_unk_E;
}

static inline void DeletePlayer(_PLAYER_INFO **&players, const int &index)
{
    SAFE_DELETE(players[index]);
}

void CLobbySkin::OnMPProcessPushMessages(DataPacket *packet, int message)
{
    m_unk_44 = message;
    switch (message) {
    case MESSAGE_PLAYER_JOINED:
        SetPlayerList(packet, 1);
        JoinUserOnGameLanuched(m_unk_164[m_unk_16C - 1]);
        break;

    case MESSAGE_SPECTATOR_JOINED:
        SetPlayerList(packet, 1);
        break;

    case MESSAGE_AUTO_MATCHED:
        SetCurrentRoom(packet);
        m_unk_164[m_unk_16C] = new _PLAYER_INFO;
        m_unk_164[m_unk_16C]->m_unk_0 = XP_API_STRNEW(&m_unk_AC);
        m_unk_164[m_unk_16C]->m_unk_4 = XP_API_STRNEW(&m_unk_BC);
        m_unk_164[m_unk_16C]->m_unk_8 = PLAYER_STATUS_IN_ROOM;
        if (m_unk_160)
            m_unk_164[m_unk_16C]->m_unk_C = XP_API_STRNEW(m_unk_160);
        m_unk_168 = m_unk_164[m_unk_16C];
        ++m_unk_16C;
        break;

    case MESSAGE_PLAYER_STATUS: {
        short length = -1;
        char *name = 0;
        packet->getShortLenString(name, length);
        int count = m_unk_16C;
        if (count > 0) {
            int i;
            for (i = 0; i < count; ++i) {
                _PLAYER_INFO *player = m_unk_164[i];
                if (XP_API_STRCMP(player->m_unk_0, name) == 0) {
                    SAFE_DELETE(name);
                    packet->getShortLenString(name, length);
                    SAFE_DELETE(name);
                    if (!packet->getByte(player->m_unk_8))
                        XP_DEBUG_OUT("OnMPProcessPushMessages: error get status failed");
                    break;
                }
            }
            if (i >= count)
                XP_DEBUG_OUT("OnMPProcessPushMessages: no find this player");
        } else {
            XP_DEBUG_OUT("OnMPProcessPushMessages: error get list failed");
        }
        SAFE_DELETE(name);
        break;
    }

    case MESSAGE_PLAYER_LEFT:
    case MESSAGE_PLAYER_KICKED: {
        const bool isOutside = !m__ROOM_INFO || !m__ROOM_INFO->m_unk_4;
        if (!isOutside) {
            short length = -1;
            char *name;
            packet->getShortLenString(name, length);
            if (XP_API_STRCMP(name, m__ROOM_INFO->m_unk_4) != 0) {
                // the room has a new master
                if (XP_API_STRCMP(name, &m_unk_AC) == 0) {
                    m_unk_190 = ENTERED_AS_MASTER;
                    m_glxPlayerMPLobby->m_unk_81 = true;
                }
                SAFE_DELETE(m__ROOM_INFO->m_unk_4);
                m__ROOM_INFO->m_unk_4 = XP_API_STRNEW(name);
                SAFE_DELETE(m__ROOM_INFO->m_unk_8);
                m__ROOM_INFO->m_unk_8 = XP_API_STRNEW(&m_unk_BC);
            }
            SAFE_DELETE(name);

            packet->getShortLenString(name, length);
            if (XP_API_STRCMP(name, &m_unk_AC) == 0) {
                SAFE_DELETE(name);
                ClearAllRoomAndPlayer(false);
                m_glxPlayerMPLobby->m_unk_60 = 2;
                SetOnlineState(static_cast<LobbyState>(3), static_cast<LobbyState>(0x1B));
                m_glxPlayerMPLobby->m_unk_60 = 2;
                break;
            }

            bool removed = false;
            for (std::list<_PLAYER_INFO *>::iterator it = m__SPECTATOR_LIST.m_unk_0.begin(); m__SPECTATOR_LIST.m_unk_0.end() != it; ++it) {
                _PLAYER_INFO *player = *it;
                if (XP_API_STRCMP(player->m_unk_0, name) == 0) {
                    delete player;
                    m__SPECTATOR_LIST.m_unk_0.erase(it);
                    removed = true;
                    break;
                }
            }
            int count = m_unk_16C;
            if (count > 0 && !removed) {
                for (int i = 0; i < count; ++i) {
                    if (XP_API_STRCMP(m_unk_164[i]->m_unk_0, name) == 0) {
                        SAFE_DELETE(m_unk_164[i]);
                        for (; i < m_unk_16C - 1; ++i)
                            m_unk_164[i] = m_unk_164[i + 1];
                        m_unk_164[i] = 0;
                        --m_unk_16C;
                        SAFE_DELETE(name);
                        break;
                    }
                }
                XP_DEBUG_OUT("OnMPProcessPushMessages: no find this player leave or kick out");
            }
            SAFE_DELETE(name);
        }
        break;
    }

    case MESSAGE_GAME_LAUNCHED:
        if (m_onlineState == 0xD || m_onlineState == 0x10) {
            m_unk_228 = XP_API_GET_TIME();
            SetOnlineState(static_cast<LobbyState>(0x13), static_cast<LobbyState>(0xD));
            m_unk_14 = SUBSTATE_DONE;
        }
        break;

    case MESSAGE_SERVER_ADDRESS: {
        if (m_onlineState != 0x13 || m_unk_14 != SUBSTATE_DONE)
            break;

        short length = 0;
        char *address = 0;
        packet->getShortLenString(address, length);
        XP_API_MEMSET(pad_1A0, 0, sizeof(pad_1A0));
        if (address)
            XP_API_STRCPY(pad_1A0, address);
        else
            XP_DEBUG_OUT("GET SERVER IP FAILED");
        SAFE_DELETE(address);

        short port = 0;
        packet->getShort(port);
        m_unk_220 = port;
        packet->getShort(port);
        m_unk_222 = port;
        int room = -1;
        packet->getInt(room);
        const bool isWrongRoom = !m__ROOM_INFO || m__ROOM_INFO->m_unk_0 != room;
        if (!isWrongRoom) {
            SetOnlineState(static_cast<LobbyState>(0x14), static_cast<LobbyState>(3));
            m_unk_228 = 0;
        } else {
            XP_DEBUG_OUT("Room ID Error.");
            m_unk_148 = ERROR_LAUNCH_FAILED;
            SetOnlineState(static_cast<LobbyState>(0xC), static_cast<LobbyState>(3));
            m_unk_14 = SUBSTATE_ERROR;
        }
        break;
    }

    case MESSAGE_ROOM_PARAMETER:
        if (m__ROOM_INFO && m__ROOM_INFO->m_unk_20) {
            delete m__ROOM_INFO->m_unk_20;
            m__ROOM_INFO->m_unk_20 = 0;
            short length = 0;
            packet->getBlob(m__ROOM_INFO->m_unk_20, length);
        }
        break;

    case MESSAGE_PLAYER_PARAMETER: {
        char *name = 0;
        short length = 0;
        packet->getShortLenString(name, length);
        char *otherName = 0;
        packet->getShortLenString(otherName, length);
        SAFE_DELETE(otherName);
        char *parameter = 0;
        packet->getBlob(parameter, length);

        const int count16 = m_unk_16C;
        if (count16 > 0)
        for (int i = 0; i != count16; ++i) {
            if (XP_API_STRCMP(m_unk_164[i]->m_unk_0, name) == 0) {
                SAFE_DELETE(m_unk_164[i]->m_unk_C);
                m_unk_164[i]->m_unk_C = new char[length + 1];
                XP_API_MEMCPY(m_unk_164[i]->m_unk_C, parameter, length);
                m_unk_164[i]->m_unk_C[length] = 0;
                break;
            }
        }
        const int count174 = m_unk_174;
        if (count174 > 0)
        for (int i = 0; i != count174; ++i) {
            if (XP_API_STRCMP(m_unk_170[i]->m_unk_0, name) == 0) {
                SAFE_DELETE(m_unk_170[i]->m_unk_C);
                m_unk_170[i]->m_unk_C = new char[length + 1];
                XP_API_MEMCPY(m_unk_170[i]->m_unk_C, parameter, length);
                m_unk_170[i]->m_unk_C[length] = 0;
                break;
            }
        }
        SAFE_DELETE(name);
        SAFE_DELETE(parameter);
        break;
    }

    case MESSAGE_PLAYER_REJOINED: {
        if (!m__ROOM_INFO)
            break;

        m_unk_4 = true;
        short length = 0;
        _PLAYER_INFO *player = new _PLAYER_INFO;
        packet->getShortLenString(player->m_unk_0, length);
        packet->getShortLenString(player->m_unk_4, length);
        packet->getByte(player->m_unk_8);
        packet->getShortLenString(player->m_unk_C, length);

        int i = 0;
        bool isRemoved = false;
        if (player->m_unk_8 == PLAYER_STATUS_SPECTATOR) {
            for (std::list<_PLAYER_INFO *>::iterator it = m__SPECTATOR_LIST.m_unk_0.begin(); it != m__SPECTATOR_LIST.m_unk_0.end(); ++it) {
                _PLAYER_INFO *spectator = *it;
                if (XP_API_STRCMP(spectator->m_unk_0, player->m_unk_0) == 0) {
                    delete spectator;
                    m__SPECTATOR_LIST.m_unk_0.erase(it);
                    isRemoved = true;
                    break;
                }
            }
            if (isRemoved) {
                m__SPECTATOR_LIST.PushBack(player);
                return;
            }
            m__SPECTATOR_LIST.PushBack(player);
        } else {
            _PLAYER_INFO *other;
            for (; i < m_unk_16C && (other = m_unk_164[i]) != 0; ++i) {
                if (XP_API_STRCMP(other->m_unk_0, player->m_unk_0) == 0) {
                    DeletePlayer(m_unk_164, i);
                    m_unk_164[i] = player;
                    isRemoved = true;
                    break;
                }
            }
            if (!isRemoved && HasFreeSlot(m__ROOM_INFO, m_unk_16C)) {
                SAFE_DELETE(m_unk_164[m_unk_16C]);
                m_unk_164[m_unk_16C] = player;
                ++m_unk_16C;
            }
        }
        break;
    }

    case MESSAGE_SAME_ACCOUNT: {
        char *name = 0;
        short length = 0;
        packet->getShortLenString(name, length);
        SAFE_DELETE(name);
        m_glxPlayerMPLobby->mpDisconnect();
        m_unk_148 = ERROR_SAME_ACCOUNT;
        m_unk_14 = SUBSTATE_ERROR;
        break;
    }
    }
}

void CLobbySkin::OnMPJoinRandedGameSessionSuccess(DataPacket *packet)
{
    if (m_onlineState != 0xC)
        return;

    SetOnlineState(static_cast<LobbyState>(0x13), static_cast<LobbyState>(3));
    m_unk_14 = SUBSTATE_DONE;
    m_unk_190 = ENTERED_RANKED_GAME;
    SetCurrentRoom(packet);
    int count = 0;
    packet->getInt(count);
    m_unk_16C = 0;
    if (count > 0)
        SetPlayerList(packet, count);
}

void CLobbySkin::OnMPJoinSessionSuccess(DataPacket *packet)
{
    if (m_onlineState != 0xC)
        return;

    SetOnlineState(static_cast<LobbyState>(0xD), static_cast<LobbyState>(3));
    if (!(m_unk_190 & ENTERED_AS_TEAM))
        m_unk_190 = ENTERED_AS_GUEST;
    int count = 0;
    packet->getInt(count);
    m_unk_16C = 0;
    if (count > 0)
        SetPlayerList(packet, count);
}

void CLobbySkin::OnMPRejoinLobbySuccess(DataPacket *packet, bool)
{
    if (m_onlineState != 0x15 && !m_unk_234)
        return;
    if (!m_unk_234 || m_unk_224)
        SetOnlineState(static_cast<LobbyState>(0xD), static_cast<LobbyState>(0x1B));

    short length = 0;
    SAFE_DELETE(m__ROOM_INFO->m_unk_4);
    packet->getShortLenString(m__ROOM_INFO->m_unk_4, length);
    packet->getByte(m__ROOM_INFO->m_unk_C);
    packet->getByte(m__ROOM_INFO->m_unk_D);
    packet->getByte(m__ROOM_INFO->m_unk_E);
    SAFE_DELETE(m__ROOM_INFO->m_unk_20);
    packet->getBlob(m__ROOM_INFO->m_unk_20, length);
    packet->getByte(m__ROOM_INFO->m_unk_1C);

    char *address = 0;
    packet->getBlob(address, length);
    XP_API_MEMSET(pad_1A0, 0, sizeof(pad_1A0));
    if (XP_API_STRLEN(address))
        XP_API_STRCPY(pad_1A0, address);
    SAFE_DELETE(address);

    short port = 0;
    packet->getShort(port);
    m_unk_220 = port;
    packet->getShort(port);
    m_unk_222 = port;

    if (m__ROOM_INFO->m_unk_1C && m_onlineState != 0x14) {
        m_unk_228 = XP_API_GET_TIME();
        SetOnlineState(static_cast<LobbyState>(0x13), static_cast<LobbyState>(3));
        m_unk_14 = SUBSTATE_DONE;
        if (XP_API_STRLEN(pad_1A0) && (m_unk_220 || m_unk_222)) {
            SetOnlineState(static_cast<LobbyState>(0x14), static_cast<LobbyState>(0xD));
            m_unk_228 = 0;
        }
    }

    m_unk_16C = 0;
    SAFE_DELETE(m_unk_164[m_unk_16C]);
    m_unk_168 = 0;
    m__SPECTATOR_LIST.m_unk_0.clear();
    int count = 0;
    packet->getInt(count);
    if (count > 0)
        SetPlayerList(packet, count);

    m_unk_224 = false;
    if (m_unk_234) {
        m_unk_234 = false;
        m_unk_230 = 0;
    }
}

void CLobbySkin::OnMPGetLobbyInfo(DataPacket *packet)
{
    if (m_onlineState != 0xB)
        return;

    m_unk_14 = SUBSTATE_DONE;
    _ROOM_INFO *room = m__ROOM_INFO;
    short length = 0;
    SAFE_DELETE(room->m_unk_4);
    packet->getShortLenString(room->m_unk_4, length);
    SAFE_DELETE(room->m_unk_20);
    packet->getBlob(room->m_unk_20, length);
    packet->getByte(room->m_unk_C);
    packet->getByte(room->m_unk_D);
    packet->getInt(room->m_unk_14);
    packet->getInt(room->m_unk_18);
    SAFE_DELETE(room->m_unk_8);
    packet->getShortLenString(room->m_unk_8, length);
    packet->getByte(room->m_unk_E);
    packet->getByte(room->m_unk_1C);
    packet->getInt(room->m_unk_10);

    int count = 0;
    if (static_cast<unsigned char>(packet->getInt(count))) {
        m_unk_16C = count;
        if (count > 0)
            SetPlayerList(packet, count);
    }
}

void CLobbySkin::SetPlayerList(DataPacket *packet, int count)
{
    for (int i = 0; i < count; ++i) {
        short length = 0;
        _PLAYER_INFO *player = new _PLAYER_INFO;
        packet->getShortLenString(player->m_unk_0, length);
        if (!player->m_unk_0)
            return;
        packet->getShortLenString(player->m_unk_4, length);
        packet->getByte(player->m_unk_8);
        packet->getShortLenString(player->m_unk_C, length);
        if (m_unk_190 & ENTERED_AS_TEAM)
            packet->getByte(player->m_unk_10);

        if (player->m_unk_8 == PLAYER_STATUS_SPECTATOR) {
            m__SPECTATOR_LIST.PushBack(player);
            if (XP_API_STRCMP(player->m_unk_0, &m_unk_AC) == 0)
                m_unk_168 = player;
        } else {
            SAFE_DELETE(m_unk_164[m_unk_16C]);
            m_unk_164[m_unk_16C] = player;
            if (XP_API_STRCMP(m_unk_164[m_unk_16C]->m_unk_0, &m_unk_AC) == 0)
                m_unk_168 = m_unk_164[m_unk_16C];
            ++m_unk_16C;
        }
    }
}

void CLobbySkin::ClearAllRoomAndPlayer(bool createRoom)
{
    m_unk_228 = 0;
    m_unk_158 = 0;
    m__ROOM_INFO = 0;
    if (m_unk_150) {
        for (int i = 0; i < MAX_ROOMS; ++i) {
            SAFE_DELETE(m_unk_150[i]);
        }
    }

    m_unk_16C = 0;
    m_unk_168 = 0;
    m__SPECTATOR_LIST.m_unk_0.clear();
    if (m_unk_164) {
        for (int i = 0; i < MAX_PLAYERS; ++i) {
            SAFE_DELETE(m_unk_164[i]);
        }
    }

    m_unk_174 = 0;
    if (m_unk_170) {
        for (int i = 0; i < MAX_PLAYERS; ++i) {
            SAFE_DELETE(m_unk_170[i]);
        }
    }

    SAFE_DELETE(m_unk_15C);
    SAFE_DELETE(m_unk_160);

    if (createRoom) {
        m_unk_150[m_unk_158] = new _ROOM_INFO;
        _ROOM_INFO *room = m_unk_150[m_unk_158];
        m__ROOM_INFO = room;
        ++m_unk_158;
        int size = XP_API_STRLEN(&m_unk_AC) + 1;
        room->m_unk_4 = new char[size];
        XP_API_MEMSET(room->m_unk_4, 0, size);
        XP_API_STRCPY(room->m_unk_4, &m_unk_AC);
    }

    m_unk_190 = 0;
    XP_API_MEMSET(pad_1A0, 0, sizeof(pad_1A0));
    m_unk_220 = 0;
    m_unk_222 = 0;
}

void CLobbySkin::OnMPKickOutPlayerSuccess()
{
    if (m_onlineState != 0x11)
        return;

    SetOnlineState(static_cast<LobbyState>(0xD), static_cast<LobbyState>(3));

    int index;
    for (index = 0; index < m_unk_16C; ++index) {
        if (XP_API_STRCMP(m_unk_164[index]->m_unk_0, m__SPECTATOR_LIST.m_unk_8) == 0)
            break;
    }
    if (index < m_unk_16C) {
        SAFE_DELETE(m_unk_164[index]);
        for (; index < m_unk_16C - 1; ++index)
            m_unk_164[index] = m_unk_164[index + 1];
        m_unk_164[m_unk_16C - 1] = 0;
        --m_unk_16C;
        return;
    }

    for (std::list<_PLAYER_INFO *>::iterator it = m__SPECTATOR_LIST.m_unk_0.begin(); m__SPECTATOR_LIST.m_unk_0.end() != it; it++) {
        _PLAYER_INFO *player = *it;
        if (XP_API_STRCMP(player->m_unk_0, m__SPECTATOR_LIST.m_unk_8) == 0) {
            delete player;
            m__SPECTATOR_LIST.m_unk_0.erase(it);
            break;
        }
    }
}

void CLobbySkin::OnMPListSessionSuccess(DataPacket *packet, LobbyVersion version)
{
    if (GetOnlineState() == LOBBY_STATE_5 || GetOnlineState() == LOBBY_STATE_6 || GetOnlineState() == LOBBY_STATE_7) {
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
}

void CLobbySkin::OnMPPushDropTeamSessionSuccess(DataPacket *packet)
{
    for (int i = 0; i < m_unk_174; ++i) {
        SAFE_DELETE(m_unk_170[i]);
    }
    m_unk_174 = 0;
    SetOnlineState(static_cast<LobbyState>(3), static_cast<LobbyState>(3));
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

    SAFE_DELETE(name);

    otherName = 0;
    packet->getShortLenString(otherName, length);
    SAFE_DELETE(otherName);

    ignoredByte = 0;
    packet->getByte(ignoredByte);

    blob = 0;
    packet->getBlob(blob, length);
    SAFE_DELETE(blob);

    if (!m_unk_174) {
        m_unk_10 = LOBBY_STATE_3;
        m_onlineState = LOBBY_STATE_3;
        m_unk_14 = 0;
    }
}

void CLobbySkin::IsHandleEventRoomInfo(int value)
{
    m_unk_14 = 1;
    _ROOM_INFO *ROOM_INFO = m_unk_150[value];
    m__ROOM_INFO = ROOM_INFO;
    m_glxPlayerMPLobby->mpSendGetLobbyInfo(ROOM_INFO->m_unk_0, 1);
}

void CLobbySkin::IsHandleEventJoinRankedGame(char *name, char *otherName, RankedGameMode rankedMode)
{
    m_unk_14 = 1;

    m_unk_150[m_unk_158] = new _ROOM_INFO;
    m__ROOM_INFO = m_unk_150[m_unk_158];
    m__ROOM_INFO->m_unk_E = rankedMode != 1 ? 4 : 2;

    SAFE_DELETE(m_unk_15C);
    if (name)
        m_unk_15C = XP_API_STRNEW(name);

    SAFE_DELETE(m_unk_160);
    if (otherName)
        m_unk_160 = XP_API_STRNEW(otherName);

    SAFE_DELETE(m__ROOM_INFO->m_unk_20);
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

void CLobbySkin::IsHandleEventAutoMatch(char *gameParameter, char *playerParameter, int minPlayers, int maxPlayers, unsigned short timeout)
{
    ClearAllRoomAndPlayer(false);
    m_unk_190 = ENTERED_BY_AUTO_MATCH;
    m_unk_22C = 0;
    m_unk_150[m_unk_158] = new _ROOM_INFO;
    m__ROOM_INFO = m_unk_150[m_unk_158];
    ++m_unk_158;
    m__ROOM_INFO->m_unk_20 = XP_API_STRNEW(gameParameter);
    m_unk_160 = XP_API_STRNEW(playerParameter);
    m_unk_14 = SUBSTATE_WAITING;
    m_glxPlayerMPLobby->mpSendAutoMatchRequest(m__ROOM_INFO->m_unk_20, XP_API_STRLEN(m__ROOM_INFO->m_unk_20), m_unk_160,
                                               XP_API_STRLEN(m_unk_160), minPlayers, maxPlayers, timeout);
}

void CLobbySkin::OnMPJoinPreDefinedRoomSessionSuccess(DataPacket *packet)
{
    if (m_onlineState != 0xC)
        return;

    SetOnlineState(static_cast<LobbyState>(0x13), static_cast<LobbyState>(3));
    m_unk_14 = SUBSTATE_DONE;
    m_unk_190 = ENTERED_PREDEFINED_ROOM;
    packet->getInt(m__ROOM_INFO->m_unk_0);

    m_unk_164[m_unk_16C] = new _PLAYER_INFO;
    m_unk_164[m_unk_16C]->m_unk_0 = XP_API_STRNEW(&m_unk_AC);
    m_unk_164[m_unk_16C]->m_unk_4 = XP_API_STRNEW(&m_unk_BC);
    m_unk_164[m_unk_16C]->m_unk_8 = PLAYER_STATUS_READY;
    if (m_unk_160)
        m_unk_164[m_unk_16C]->m_unk_C = XP_API_STRNEW(m_unk_160);
    m_unk_168 = m_unk_164[m_unk_16C];
    ++m_unk_16C;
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
            const int retryDelay = m_onlineState == LOBBY_STATE_20 ? 120000 : 60000;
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

void CLobbySkin::OnMPDisconnectSuccess()
{
    if (m_onlineState != 0x1A)
        return;

    m_unk_14 = SUBSTATE_DONE;
    Disconnect();
    SetOnlineState(static_cast<LobbyState>(0x1B), static_cast<LobbyState>(0x1B));
    m_unk_190 = 0;
}

void CLobbySkin::IsHandleEventJoinRankedGameCancel()
{
    SetOnlineState(static_cast<LobbyState>(0x12), static_cast<LobbyState>(3));
    ClearAllRoomAndPlayer(false);
    m_unk_14 = SUBSTATE_WAITING;
    m_glxPlayerMPLobby->mpSendCancelRankedGameRequest();
}

void CLobbySkin::OnMPGameOver()
{
    m_unk_224 = true;
    XP_API_MEMSET(pad_1A0, 0, sizeof(pad_1A0));
    m_unk_220 = 0;
    m_unk_222 = 0;

    if (m_unk_190 == ENTERED_BY_AUTO_MATCH || m_unk_190 == ENTERED_PREDEFINED_ROOM || m_unk_190 == ENTERED_RANKED_GAME
        || m_unk_190 == ENTERED_AS_TEAM) {
        SetOnlineState(static_cast<LobbyState>(0x12), static_cast<LobbyState>(3));
        IsHandleEventLeaveRoom();
    } else if (!m_unk_234) {
        IsHandleEventRejoinRoom(0);
    } else {
        m_unk_148 = ERROR_CONNECTION_LOST;
        m_unk_14 = SUBSTATE_ERROR;
    }
}

void CLobbySkin::IsHandleEventLeaveTeam()
{
    SetOnlineState(static_cast<LobbyState>(0x18), static_cast<LobbyState>(3));
    m_unk_14 = SUBSTATE_WAITING;
    m_glxPlayerMPLobby->mpSendLeaveTeam();
}

void CLobbySkin::OnMPJoinTeamSessionSuccess(DataPacket *packet)
{
    if (m_onlineState != 0x17)
        return;

    m_unk_174 = 0;
    int error;
    packet->getInt(error);
    if (error) {
        OnMPFunctionError(const_cast<char *>("Join team fail."), error);
        return;
    }

    char *name = 0;
    short length = 0;
    packet->getShortLenString(name, length);
    packet->getShortLenString(name, length);
    SAFE_DELETE(name);
    int team = 0;
    packet->getInt(team);
    int count = 0;
    packet->getInt(count);
    m_unk_16C = 0;
    if (count > 0)
        SetTeamList(packet, count);
    m_unk_190 |= ENTERED_AS_GUEST;
    SetOnlineState(static_cast<LobbyState>(0x19), static_cast<LobbyState>(3));
}

void CLobbySkin::OnMPLeaveTeamSessionSuccess(DataPacket *)
{
    m_unk_10 = static_cast<LobbyState>(3);
    m_onlineState = static_cast<LobbyState>(3);
    m_unk_14 = 0;
}

void CLobbySkin::OnMPPushTeamGameRoomSessionSuccess(DataPacket *packet)
{
    SetCurrentRoom(packet);
    m_unk_10 = LOBBY_STATE_3;
    m_onlineState = LOBBY_STATE_12;
    m_unk_14 = 1;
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

    m_unk_164[m_unk_16C] = new _PLAYER_INFO;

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

void CLobbySkin::IsHandleEventBack(bool back)
{
    if ((m_unk_148 == 0x4080 && !m_unk_234) || IsLobbyError() == 2) {
        m_unk_148 = 0;
        m_unk_10 = LOBBY_STATE_3;
        m_onlineState = LOBBY_STATE_18;
        m_unk_14 = 0;
        IsHandleEventLeaveRoom();
        return;
    }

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
            SAFE_DELETE(name);

            char *otherName = 0;
            length = 0;
            packet->getShortLenString(otherName, length);
            if (static_cast<unsigned short>(length - 1) <= 0xe) {
                XP_API_MEMSET(&m_unk_BC, 0, 0x10);
                XP_API_STRCPY(&m_unk_BC, otherName);
                SAFE_DELETE(otherName);
                m_unk_14 = 2;
                return;
            }
        }
    }
    m_unk_14 = 3;
}

void CLobbySkin::OnMPStartGameSuccess(DataPacket *)
{
    if (m_onlineState == LOBBY_STATE_19) {
        m_unk_228 = XP_API_GET_TIME();
        m_unk_14 = 2;
    }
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

void CLobbySkin::OnMPAutoMatchRequesetCancel()
{
    if (m_onlineState == LOBBY_STATE_9)
        m_unk_14 = 2;
}

void CLobbySkin::OnMPPushUserJoinSessionSuccess(DataPacket *packet)
{
    if (m_onlineState == LOBBY_STATE_25)
        SetTeamList(packet, 1);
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

void CLobbySkin::OnMPLeaveSessionSuccess()
{
    if (m_onlineState != LOBBY_STATE_18)
        return;

    m_unk_14 = 2;
    if (m_unk_190 == 0x20)
        IsHandleEventLeaveTeam();
    m_unk_190 = 0;
}

void CLobbySkin::OnMPSetParamSuccess(int parameter)
{
    if (m_onlineState == LOBBY_STATE_15) {
        m_unk_14 = 2;
        SAFE_DELETE(m_unk_168->m_unk_C);
        m_unk_168->m_unk_C = XP_API_STRNEW(m_unk_160);
        return;
    }

    if (m_onlineState == LOBBY_STATE_14) {
        m_unk_14 = 2;
        SAFE_DELETE(m__ROOM_INFO->m_unk_20);
        m__ROOM_INFO->m_unk_20 = XP_API_STRNEW(m_unk_15C);
        return;
    }

    if (m_onlineState == LOBBY_STATE_16) {
        m_unk_14 = 2;
        if (parameter == 0x28)
            m_unk_168->m_unk_8 = 3;
    }
}

void CLobbySkin::OnMPFunctionError(char *, int error)
{
    m_unk_14 = 3;
    m_unk_148 = error;
}

void CLobbySkin::IsHandleEventConnect()
{
    if (!m_unk_234)
        m_unk_14 = 1;

    if (!m_glxPlayerMPLobby)
        m_glxPlayerMPLobby = new GLXPlayerMPLobby(this, &m_unk_48);

    XP_API_STRCPY(&m_glxPlayerMPLobby->m_unk_8, &m_unk_AC);
    m_glxPlayerMPLobby->mpSendEstablishConnection();
}

void CLobbySkin::IsHandleEventGetPlayerCounter()
{
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendGetPlayerCounter();
}

void CLobbySkin::IsHandleEventJoinPredefineRoom(
    char *name,
    char *otherName,
    int roomType,
    std::map<int, std::string> roomTypes)
{
    m_unk_14 = 1;

    m_unk_150[m_unk_158] = new _ROOM_INFO;
    m__ROOM_INFO = m_unk_150[m_unk_158];
    m__ROOM_INFO->m_unk_E = static_cast<unsigned char>(roomType);

    SAFE_DELETE(m__ROOM_INFO->m_unk_20);
    if (name)
        m__ROOM_INFO->m_unk_20 = XP_API_STRNEW(name);

    ++m_unk_158;
    int otherNameLength = static_cast<int>(strlen(otherName));
    int nameLength = static_cast<int>(strlen(name));
    m_glxPlayerMPLobby->mpSendJoinPredefinedLobby(
        name,
        nameLength,
        otherName,
        otherNameLength,
        roomType,
        roomTypes);
}

void CLobbySkin::IsHandleEventLeaveRoom()
{
    ClearAllRoomAndPlayer(0);
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendLeaveLobby();
}

void CLobbySkin::IsHandleEventJoinRoom(int index, unsigned char roomType, char *name)
{
    m_unk_14 = 1;
    m__ROOM_INFO = m_unk_150[index];
    int nameLength = 0;
    if (name)
        nameLength = XP_API_STRLEN(name);
    m_glxPlayerMPLobby->mpSendJoinLobby(m__ROOM_INFO->m_unk_0, roomType, name, nameLength);
}

void CLobbySkin::IsHandleEventKickOut(char *playerName)
{
    m_unk_14 = 1;
    char *kickOutName = m__SPECTATOR_LIST.m_unk_8;
    XP_API_STRCPY(kickOutName, playerName);
    m_glxPlayerMPLobby->mpSendKickOut(kickOutName);
}

void CLobbySkin::IsHandleEventSetPlayerParam(char *parameter)
{
    m_unk_14 = 1;
    SAFE_DELETE(m_unk_160);
    if (parameter)
        m_unk_160 = XP_API_STRNEW(parameter);
    int parameterLength = XP_API_STRLEN(parameter);
    m_glxPlayerMPLobby->mpSendSetUserParameter(parameter, parameterLength);
}

void CLobbySkin::IsHandleEventSetGameParam(char *parameter, CLobbyParameterAndQuery *query)
{
    m_unk_14 = 1;
    SAFE_DELETE(m_unk_15C);
    if (parameter)
        m_unk_15C = XP_API_STRNEW(parameter);
    int parameterLength = XP_API_STRLEN(parameter);
    m_glxPlayerMPLobby->mpSendSetGameParameter(parameter, parameterLength, query);
}

void CLobbySkin::IsHandleEventSetReady()
{
    if (m_unk_168->m_unk_8 != 2)
        return;

    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendSetPlayerStatus(3);
}

void CLobbySkin::IsHandleEventFilterRoom_Name(char *roomName)
{
    ClearAllRoomAndPlayer(false);
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendGetLobbyForName(roomName, LOBBY_VERSION_1);
}

void CLobbySkin::IsHandleEventFilterRoom_Condition()
{
    ClearAllRoomAndPlayer(false);
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendGetLobbyList(
        m_unk_144,
        m_roomFilter.m_unk_0,
        m_roomFilter.m_unk_4,
        m_roomFilter.m_lobbyParameterAndQuery,
        m_roomFilter.m_unk_5,
        LOBBY_VERSION_2);
}

void CLobbySkin::IsHandleEventFilterRoom_Friend(unsigned char isFriend)
{
    ClearAllRoomAndPlayer(false);
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendGetLobbyForFriend(
        m_unk_144,
        isFriend,
        m__FRIEND_LIST.m_unk_14,
        m__FRIEND_LIST.m_unk_C,
        m__FRIEND_LIST.m_unk_10,
        m_roomFilter.m_lobbyParameterAndQuery,
        m_roomFilter.m_unk_5,
        LOBBY_VERSION_2);
}

void CLobbySkin::IsHandleDisconnect()
{
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendDisconnect();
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

void CLobbySkin::OnMPStartGameAsSingleSessionSuccess()
{
    m_unk_14 = 2;
}

void CLobbySkin::SetCurrentRoom(DataPacket *packet)
{
    ClearCurrentRoom(true);
    packet->getInt(m__ROOM_INFO->m_unk_0);
    short length = 0;
    packet->getShortLenString(m__ROOM_INFO->m_unk_4, length);
    packet->getShortLenString(m__ROOM_INFO->m_unk_8, length);
    packet->getByte(m__ROOM_INFO->m_unk_E);
    packet->getByte(m__ROOM_INFO->m_unk_1C);
    packet->getByte(m__ROOM_INFO->m_unk_C);
    packet->getByte(m__ROOM_INFO->m_unk_D);
    packet->getInt(m__ROOM_INFO->m_unk_14);
    packet->getInt(m__ROOM_INFO->m_unk_18);
    packet->getBlob(m__ROOM_INFO->m_unk_20, length);
}

void CLobbySkin::ClearCurrentRoom(bool createRoom)
{
    if (m_unk_150 && m__ROOM_INFO) {
        for (int i = 0; i < m_unk_158; ++i) {
            if (m__ROOM_INFO == m_unk_150[i]) {
                delete m__ROOM_INFO;
                m_unk_150[i] = 0;
                m__ROOM_INFO = 0;
                m_unk_150[i] = m_unk_150[m_unk_158 - 1];
                --m_unk_158;
                break;
            }
        }
    }
    if (createRoom) {
        m_unk_150[m_unk_158] = new _ROOM_INFO;
        m__ROOM_INFO = m_unk_150[m_unk_158];
        ++m_unk_158;
    }
}

void CLobbySkin::SetTeamList(DataPacket *packet, int count)
{
    for (int i = 0; i < count; ++i) {
        short length = 0;
        _PLAYER_INFO *player = new _PLAYER_INFO;
        packet->getShortLenString(player->m_unk_0, length);
        if (!player->m_unk_0)
            return;
        packet->getShortLenString(player->m_unk_4, length);
        packet->getByte(player->m_unk_8);
        packet->getShortLenString(player->m_unk_C, length);

        SAFE_DELETE(m_unk_170[m_unk_174]);
        m_unk_170[m_unk_174] = player;
        if (XP_API_STRCMP(m_unk_170[m_unk_174]->m_unk_0, &m_unk_AC) == 0)
            m_unk_168 = m_unk_170[m_unk_174];
        ++m_unk_174;
    }
}

int CLobbySkin::IsLobbyError()
{
    // the connection is lost
    switch (m_unk_148) {
    case 0x4013:
    case 0x4014:
    case 0x402B:
    case 0x402D:
    case 0x402F:
    case 0x4032:
    case ERROR_SAME_ACCOUNT:
        return 1;
    }
    // the room is lost
    switch (m_unk_148) {
    case 0x400F:
    case 0x4016:
    case 0x4021:
    case 0x4028:
    case 0x4029:
    case 0x402A:
    case 0x4030:
    case ERROR_LAUNCH_FAILED:
        return 2;
    }
    switch (m_unk_148) {
    case 0x400E:
    case 0x4020:
    case 0x402E:
    case 0x4052:
    case 0x4053:
    case 0x4054:
    case 0x4055:
        return 3;
    }
    bool noError = m_unk_148 == 0x4031 || m_unk_148 == 0;
    return !noError;
}

void CLobbySkin::Disconnect()
{
    if (m_glxPlayerMPLobby) {
        m_glxPlayerMPLobby->mpDisconnect();
        SAFE_DELETE(m_glxPlayerMPLobby);
    }
    m_unk_230 = -1;
    m_unk_234 = false;
}

void CLobbySkin::IsHandleEventFilterRoom_NameWithGameCenter(char *text)
{
    IsHandleEventFilterRoom_Name(text);
}

void CLobbySkin::IsHandleEventJoinRoomWithGameCenter(int value, unsigned char value2, char *text)
{
    IsHandleEventJoinRoom(value, value2, text);
}

void CLobbySkin::SetOnlineState(LobbyState state, LobbyState returnState)
{
    m_unk_10 = returnState;
    m_onlineState = state;
    m_unk_14 = 0;
}

LobbyState CLobbySkin::GetOnlineState()
{
    return m_onlineState;
}
