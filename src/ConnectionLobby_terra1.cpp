// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/ConnectionLobby.h"
#include "game/CIPhoneSocket.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/DataPacketLobby.h"

extern "C" {
int XP_API_GET_TIME();
int XP_API_STRLEN(const char *);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_DEBUG_OUT(const char *, ...);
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

    int friendCount = 0;
    for (std::list<std::string>::iterator it = friendNames.begin();
         friendNames.end() != it; ++it) {
        ++friendCount;
    }
    packet->addByte(static_cast<unsigned char>(friendCount));

    for (std::list<std::string>::iterator it = friendNames.begin();
         friendNames.end() != it; ++it) {
        std::string friendName(*it);
        packet->addShortLenString(
            friendName.c_str(), static_cast<short>(friendName.size()));
    }

    packet->packMessage();
    saveRetryData(packet);
    addOutgoingPacket(packet);
}

void ConnectionLobby::sendData()
{
    if (!m_unk_2024)
        return;

    if (!isConnected()) {
        XP_DEBUG_OUT("sendData: PPP not open, disconnect.");
        disconnect();
        return;
    }

    if (m_ciPhoneSocket->Select(GLXPlayerSocket::XSOCKET_SELECT_FLAG_1) < 0) {
        XP_DEBUG_OUT("sendData: select error.");
        return;
    }

    if (m_ciPhoneSocket->Send(
            reinterpret_cast<char *>(m_unk_2024->getMessageBody()),
            m_unk_2024->getMessageLen()) < 0) {
        disconnect();
        return;
    }

    m_unk_2034 = XP_API_GET_TIME();
    DataPacket *sent = m_unk_2024;
    m_unk_2024 = sent->getNextPacket();
    delete sent;

    if (m_unk_2024)
        sendData();
    else
        m_unk_2028 = 0;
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

        if (m_unk_2044 < m_unk_2048) {
            m_unk_2044 += recvResult;
        }
        if (m_unk_2044 == m_unk_2048) {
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
        if (m_unk_2044 > m_unk_2048) {
            disconnect();
            XP_DEBUG_OUT("ConnectionLobby::receiveDataLen-- error,more data\n");
            return -4;
        }
        return recvResult;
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

    if (m_unk_2044 < m_unk_2048) {
        m_unk_2044 += recvResult;
    }
    if (m_unk_2044 == m_unk_2048) {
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
    if (m_unk_2044 > m_unk_2048) {
        disconnect();
        XP_DEBUG_OUT(
            "ConnectionLobby::receiveDataLen-- more data, step1: m_iNeedRecvDataLen = %d, m_iRecvDataBufLen = %d\n",
            m_unk_2048, m_unk_2044);
        return -4;
    }
    return recvResult;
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

void ConnectionLobby::sendJoinPredefinedLobbyPackage(char *first, int firstLength,
    char *second, int secondLength, int players, CLobbyParameterAndQuery *firstQuery,
    CLobbyParameterAndQuery *secondQuery)
{
    DataPacketLobby *packet = new DataPacketLobby();
    packet->InitMessage(103);
    packet->addBlob(first, static_cast<short>(firstLength));
    packet->addBlob(second, static_cast<short>(secondLength));
    packet->addShort(static_cast<short>(players));
    int length;
    char *data = NULL;
    if (firstQuery) {
        length = 0;
        data = firstQuery->PackParameter(length);
    }
    if (data) {
        packet->addQueryString(data, static_cast<short>(length));
        delete data;
    } else {
        packet->addByte(0);
    }
    data = NULL;
    if (secondQuery) {
        length = 0;
        data = secondQuery->PackParameter(length);
    }
    if (data) {
        packet->addQueryString(data, static_cast<short>(length));
        delete data;
    } else {
        packet->addByte(0);
    }
    packet->packMessage();
    saveRetryData(packet);
    addOutgoingPacket(packet);
}

void ConnectionLobby::sendGetLobbyListPackage(int, int start, int count,
    unsigned char filter, CLobbyParameterAndQuery *query, unsigned char mode,
    LobbyVersion version)
{
    DataPacketLobby *packet = new DataPacketLobby();
    if (version == LOBBY_VERSION_2)
        packet->InitMessage(0x80);
    else if (version == LOBBY_VERSION_1)
        packet->InitMessage(0x60);
    else
        packet->InitMessage(13);
    packet->addInt(start);
    packet->addByte(filter);
    packet->addInt(count);
    char *data = NULL;
    int length = 0;
    if (query) {
        data = query->PackParameter(length);
    }
    if (!data || length <= 0) {
        packet->addByte(0);
    } else {
        packet->addQueryString(data, static_cast<short>(length));
    }
    if (data) {
        delete data;
    }
    packet->addByte(mode);
    packet->packMessage();
    saveRetryData(packet);
    addOutgoingPacket(packet);
}

void ConnectionLobby::sendGetLobbyForName(char *name, LobbyVersion version)
{
    DataPacketLobby *packet = new DataPacketLobby();
    if (version == LOBBY_VERSION_2)
        packet->InitMessage(0x82);
    else if (version == LOBBY_VERSION_1)
        packet->InitMessage(0x61);
    else
        packet->InitMessage(0x34);
    packet->addInt(0);
    packet->addByte(0);
    packet->addInt(0);
    packet->addBlob(name, static_cast<short>(XP_API_STRLEN(name)));
    packet->packMessage();
    saveRetryData(packet);
    addOutgoingPacket(packet);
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

    if (version == LOBBY_VERSION_2)
        packet->InitMessage(0x84);
    else if (version == LOBBY_VERSION_1)
        packet->InitMessage(0x63);
    else
        packet->InitMessage(0x36);

    packet->addInt(lobbyId);
    packet->addByte(param2);
    packet->addInt(0);
    packet->addByte(param1);
    packet->addByte(param2);

    if (friendName != NULL && friendNameLength > 0) {
        packet->addQueryString(friendName, static_cast<short>(friendNameLength));
    }

    if (version == LOBBY_VERSION_2) {
        char *queryData = NULL;
        int queryLength = 0;
        if (parameterQuery != NULL) {
            queryData = parameterQuery->PackParameter(queryLength);
        }
        if (queryData == NULL || queryLength <= 0) {
            packet->addByte(0);
        } else {
            packet->addQueryString(queryData, static_cast<short>(queryLength));
        }
        if (queryData != NULL) {
            delete queryData;
        }
        packet->addByte(gameMode);
    }

    packet->packMessage();
    saveRetryData(packet);
    addOutgoingPacket(packet);
}

void ConnectionLobby::saveRetryData(DataPacket *packet)
{
    if (packet == NULL)
        return;

    cleanRetryData();
    m_dataPacketLobby = new DataPacketLobby();
    m_dataPacketLobby->setMessageBody(
        reinterpret_cast<unsigned char *>(packet->getMessageBody()),
        packet->getMessageLen());
    m_unk_2038 = XP_API_GET_TIME();
}
