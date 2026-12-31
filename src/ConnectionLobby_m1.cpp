#include "game/ConnectionLobby.h"
#include "game/CIPhoneSocket.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/DataPacketLobby.h"

extern "C" {
int XP_API_STRLEN(const char *);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_DEBUG_OUT(const char *, ...);
}

void ConnectionLobby::sendGetLobbyForFriend(
    int lobbyId,
    unsigned char param1,
    unsigned char param2,
    char *friendName,
    int friendNameLength,
    CLobbyParameterAndQuery *parameterQuery,
    unsigned char gameMode,
    LobbyVersion version)
{
    DataPacketLobby *packet = new DataPacketLobby();

    if (version == LOBBY_VERSION_2) {
        packet->InitMessage(0x84);
    } else if (version == LOBBY_VERSION_1) {
        packet->InitMessage(0x63);
    } else {
        packet->InitMessage(0x36);
    }

    packet->addInt(lobbyId);
    packet->addByte(param2);
    packet->addInt(0);
    packet->addByte(param1);
    packet->addByte(param2);

    if (friendName != NULL && friendNameLength > 0) {
        packet->addQueryString(friendName, static_cast<short>(friendNameLength));
    }

    if (version == LOBBY_VERSION_2) {
        bool addedQuery = false;
        if (parameterQuery != NULL) {
            int queryLength = 0;
            char *queryData = parameterQuery->PackParameter(queryLength);
            if (queryData != NULL) {
                if (queryLength > 0) {
                    packet->addQueryString(queryData, static_cast<short>(queryLength));
                } else {
                    packet->addByte(0);
                }
                delete queryData;
                addedQuery = true;
            }
        }
        if (!addedQuery) {
            packet->addByte(0);
        }
        packet->addByte(gameMode);
    }

    packet->packMessage();
    saveRetryData(packet);
    addOutgoingPacket(packet);
}

void ConnectionLobby::sendCreateLobbyPackage(
    int lobbyId,
    char *lobbyName,
    unsigned char param1,
    unsigned char param2,
    int maxPlayers,
    char *blob1,
    int blob1Length,
    char *blob2,
    int blob2Length,
    CLobbyParameterAndQuery *parameterQuery,
    int gameVersion)
{
    DataPacketLobby *packet = new DataPacketLobby();
    packet->InitMessage(0x87);

    packet->addShortLenString(
        lobbyName, static_cast<short>(XP_API_STRLEN(lobbyName)));
    packet->addByte(param1);
    packet->addByte(param2);
    packet->addShort(static_cast<short>(maxPlayers));
    packet->addBlob(blob1, static_cast<short>(blob1Length));
    packet->addBlob(blob2, static_cast<short>(blob2Length));

    if (parameterQuery != NULL) {
        int queryLength = 0;
        char *queryData = parameterQuery->PackParameter(queryLength);
        if (queryData != NULL) {
            packet->addQueryString(queryData, static_cast<short>(queryLength));
            delete queryData;
        } else {
            packet->addByte(0);
        }
    } else {
        packet->addByte(0);
    }

    packet->addInt(gameVersion);
    packet->packMessage();
    saveRetryData(packet);
    addOutgoingPacket(packet);
}

int ConnectionLobby::receiveDataLen()
{
    if (m_unk_204C == 0) {
        m_unk_2048 = 2;
        char *recvBuffer = reinterpret_cast<char *>(&m_unk_F);
        if (m_unk_2044 == 0) {
            XP_API_MEMSET(&m_unk_F, 0, 0x1001);
        }

        int selectResult = m_ciPhoneSocket->Select(
            GLXPlayerSocket::XSOCKET_SELECT_FLAG_0);
        if (selectResult < 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, select error\n");
            return -1;
        }
        if (!m_ciPhoneSocket->IsReadyForRW()) {
            return selectResult;
        }

        int recvResult = m_ciPhoneSocket->Recv(
            recvBuffer + m_unk_2044, m_unk_2048 - m_unk_2044);
        if (recvResult < 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive error\n");
            return -2;
        }
        if (recvResult == 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive empty\n");
            disconnect();
            return -6;
        }

        int received = m_unk_2044;
        if (received < m_unk_2048) {
            received += recvResult;
            m_unk_2044 = received;
        }
        if (received == m_unk_2048) {
            int packetLength = (m_unk_F << 8) | m_unk_10;
            m_unk_2048 = packetLength;
            if (packetLength > 0x1000) {
                disconnect();
                XP_DEBUG_OUT(
                    "ConnectionLobby::receiveDataLen-- error,more than 2048 ONLINE_MAX_PACKET_SIZE\n");
                return -3;
            }
            m_unk_2044 = 0;
            m_unk_204C = 1;
            m_unk_11 = 0;
            return recvResult;
        }
        if (received <= m_unk_2048) {
            return recvResult;
        }

        disconnect();
        XP_DEBUG_OUT("ConnectionLobby::receiveDataLen-- error,more data\n");
        return -4;
    }

    if (m_unk_204C != 1) {
        XP_DEBUG_OUT(
            "ConnectionLobby::receiveDataLen-- error m_iRecvStep = %d\n",
            m_unk_204C);
        return -5;
    }

    char *recvBuffer = reinterpret_cast<char *>(&m_unk_F);
    if (m_unk_2044 == 0) {
        XP_API_MEMSET(&m_unk_F, 0, 0x1001);
    }

    int selectResult = m_ciPhoneSocket->Select(
        GLXPlayerSocket::XSOCKET_SELECT_FLAG_0);
    if (selectResult < 0) {
        XP_DEBUG_OUT("Connection::receiveDataLen-- error, select error\n");
        return -1;
    }
    if (!m_ciPhoneSocket->IsReadyForRW()) {
        return selectResult;
    }

    int recvResult = m_ciPhoneSocket->Recv(
        recvBuffer + m_unk_2044, m_unk_2048 - m_unk_2044);
    if (recvResult < 0) {
        XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive error\n");
        return -2;
    }
    if (recvResult == 0) {
        XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive empty\n");
        disconnect();
        return 0;
    }

    int received = m_unk_2044;
    if (received < m_unk_2048) {
        received += recvResult;
        m_unk_2044 = received;
    }
    if (received == m_unk_2048) {
            DataPacketLobby *packet = new DataPacketLobby();
            packet->setMessageBody(
                reinterpret_cast<unsigned char *>(&m_unk_F), m_unk_2044);
            addIncomingPacket(packet);
            XP_API_MEMSET(&m_unk_F, 0, 0x80);
        m_unk_2044 = 0;
            m_unk_204C = 0;
            m_unk_2048 = 0;
        return recvResult;
    }
    if (received <= m_unk_2048) {
        return recvResult;
    }

    disconnect();
    XP_DEBUG_OUT(
        "ConnectionLobby::receiveDataLen-- more data, step1: m_iNeedRecvDataLen = %d, m_iRecvDataBufLen = %d\n",
        m_unk_2048, m_unk_2044);
    return -4;
}

static inline int countFriendNames(const std::list<std::string> &names)
{
    int friendCount = 0;
    for (std::list<std::string>::const_iterator it = names.begin();
         it != names.end(); it++, ++friendCount) {
    }
    return friendCount;
}

void ConnectionLobby::sendCreateLobbyPackageWithGameCenter(
    int lobbyId,
    char *lobbyName,
    unsigned char param1,
    unsigned char param2,
    int maxPlayers,
    char *blob1,
    int blob1Length,
    char *blob2,
    int blob2Length,
    CLobbyParameterAndQuery *parameterQuery,
    std::list<std::string> friendNames,
    int gameVersion)
{
    DataPacketLobby *packet = new DataPacketLobby();
    packet->InitMessage(0x87);

    packet->addShortLenString(
        lobbyName, static_cast<short>(XP_API_STRLEN(lobbyName)));
    packet->addByte(param1);
    packet->addByte(param2);
    packet->addShort(static_cast<short>(maxPlayers));
    packet->addBlob(blob1, static_cast<short>(blob1Length));
    packet->addBlob(blob2, static_cast<short>(blob2Length));

    if (parameterQuery != NULL) {
        int queryLength = 0;
        char *queryData = parameterQuery->PackParameter(queryLength);
        if (queryData != NULL) {
            packet->addQueryString(queryData, static_cast<short>(queryLength));
            delete queryData;
        } else {
            packet->addByte(0);
        }
    } else {
        packet->addByte(0);
    }

    packet->addInt(gameVersion);

    packet->addByte(static_cast<unsigned char>(countFriendNames(friendNames)));

    for (std::list<std::string>::iterator it = friendNames.begin();
         it != friendNames.end(); it++) {
        std::string friendName = *it;
        packet->addShortLenString(
            friendName.c_str(), static_cast<short>(friendName.size()));
    }

    packet->packMessage();
    saveRetryData(packet);
    addOutgoingPacket(packet);
}
