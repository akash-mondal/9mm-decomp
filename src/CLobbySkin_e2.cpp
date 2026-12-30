#include "game/CLobbySkin.h"
#include "game/GLXPlayerMPLobby.h"
#include "game/_ROOM_INFO.h"

extern "C" {
int XP_API_STRLEN(const char *);
char *XP_API_STRNEW(const char *);
char *XP_API_STRCPY(char *, const char *);
}

struct CLobbyRoomEntry {
    char *m_unk_0;
    char *m_unk_4;
    unsigned char m_unk_8;
    char *m_unk_C;
    unsigned char m_unk_10;
};

void CLobbySkin::IsHandleDisconnect()
{
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendDisconnect();
}

void CLobbySkin::IsHandleEventFilterRoom_Friend(unsigned char isFriend)
{
    ClearAllRoomAndPlayer(false);
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendGetLobbyForFriend(
        m_unk_144,
        isFriend,
        m__FRIEND_LIST.m_unk_14,
        reinterpret_cast<char *>(m__FRIEND_LIST.m_unk_C),
        static_cast<int>(m__FRIEND_LIST.m_unk_10),
        m_lobbyParameterAndQuery,
        m_unk_199,
        LOBBY_VERSION_2);
}

void CLobbySkin::IsHandleEventFilterRoom_Condition()
{
    ClearAllRoomAndPlayer(false);
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendGetLobbyList(
        m_unk_144,
        m_unk_194,
        m_unk_198,
        m_lobbyParameterAndQuery,
        m_unk_199,
        LOBBY_VERSION_2);
}

void CLobbySkin::IsHandleEventFilterRoom_Name(char *roomName)
{
    ClearAllRoomAndPlayer(false);
    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendGetLobbyForName(roomName, LOBBY_VERSION_1);
}

void CLobbySkin::IsHandleEventSetReady()
{
    if (m_unk_168->m_unk_8 != 2)
        return;

    m_unk_14 = 1;
    m_glxPlayerMPLobby->mpSendSetPlayerStatus(3);
}

void CLobbySkin::IsHandleEventSetGameParam(char *parameter, CLobbyParameterAndQuery *query)
{
    m_unk_14 = 1;
    if (m_unk_15C) {
        delete m_unk_15C;
        m_unk_15C = 0;
    }
    if (parameter)
        m_unk_15C = XP_API_STRNEW(parameter);
    int parameterLength = XP_API_STRLEN(parameter);
    m_glxPlayerMPLobby->mpSendSetGameParameter(parameter, parameterLength, query);
}

void CLobbySkin::IsHandleEventSetPlayerParam(char *parameter)
{
    m_unk_14 = 1;
    if (m_unk_160) {
        delete m_unk_160;
        m_unk_160 = 0;
    }
    if (parameter)
        m_unk_160 = XP_API_STRNEW(parameter);
    int parameterLength = XP_API_STRLEN(parameter);
    m_glxPlayerMPLobby->mpSendSetUserParameter(parameter, parameterLength);
}

void CLobbySkin::IsHandleEventKickOut(char *playerName)
{
    m_unk_14 = 1;
    char *kickOutName = reinterpret_cast<char *>(&m__SPECTATOR_LIST.m__PLAYER_INFO);
    XP_API_STRCPY(kickOutName, playerName);
    m_glxPlayerMPLobby->mpSendKickOut(kickOutName);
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

void CLobbySkin::IsHandleEventLeaveRoom()
{
    ClearAllRoomAndPlayer(false);
    m_unk_14 = 1;
    using LobbyMethod = void (CLobbySkin::*)();
    LobbyMethod sendLeaveLobby = reinterpret_cast<LobbyMethod>(&GLXPlayerMPLobby::mpSendLeaveLobby);
    [[clang::musttail]] return (reinterpret_cast<CLobbySkin *>(m_glxPlayerMPLobby)->*sendLeaveLobby)();
}

void CLobbySkin::IsHandleEventJoinPredefineRoom(
    char *name,
    char *otherName,
    int roomType,
    std::map<int, std::string> roomTypes)
{
    m_unk_14 = 1;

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
    m_unk_150[m_unk_158] = room;
    m__ROOM_INFO = m_unk_150[m_unk_158];
    m__ROOM_INFO->m_unk_E = static_cast<unsigned char>(roomType);

    if (m__ROOM_INFO->m_unk_20) {
        delete m__ROOM_INFO->m_unk_20;
        m__ROOM_INFO->m_unk_20 = 0;
    }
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

void CLobbySkin::IsHandleEventGetPlayerCounter()
{
    m_unk_14 = 1;
    using LobbyMethod = void (CLobbySkin::*)();
    LobbyMethod getPlayerCounter = reinterpret_cast<LobbyMethod>(&GLXPlayerMPLobby::mpSendGetPlayerCounter);
    [[clang::musttail]] return (reinterpret_cast<CLobbySkin *>(m_glxPlayerMPLobby)->*getPlayerCounter)();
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

void CLobbySkin::OnMPFunctionError(char *, int error)
{
    m_unk_14 = 3;
    m_unk_148 = error;
}

