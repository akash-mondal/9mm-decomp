#include "game/ConnectionLobby.h"
#include "game/DataPacket.h"
#include "game/DataPacketLobby.h"
#include "functions.h"
#include "globals.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/CIPhoneSocket.h"


void ConnectionLobby::sendCancelAutoMatchPackage()
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x4a);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendGetPlayerCounter()
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x65);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendLeaveTeamPackage()
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x72);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

extern "C" int XP_API_GET_TIME();

void ConnectionLobby::sendSetUserParameter(char *text, short value)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x24);
    dataPacket->addBlob(text, value);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendGetLobbyInfo(int value, bool enabled)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x16);
    dataPacket->addInt(value);
    dataPacket->addByte(static_cast<unsigned int>(enabled));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

bool ConnectionLobby::keepConnectionAlive()
{
    int number = XP_API_GET_TIME();
    if ((number - m_unk_2034) <= 10000) {
        return 0;
    }
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(9);
    dataPacket->packMessage();
    addOutgoingPacket(dataPacket);
    return 1;
}

extern "C" int XP_API_STRLEN(...);

void ConnectionLobby::sendSetGameParameter(char *text, short value, CLobbyParameterAndQuery *lobbyParameterAndQuery)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x21);
    dataPacket->addBlob(text, value);
    if (lobbyParameterAndQuery) {
        int number = 0;
        char *text2 = lobbyParameterAndQuery->PackParameter(*&number);
        if (text2) {
            dataPacket->addQueryString(text2, static_cast<short>(number));
            delete text2;
        } else {
            dataPacket->addByte(0);
        }
    }
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendRankedGamePackage(char *text, int value, char *text2, int value2, unsigned short value3)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x69);
    dataPacket->addBlob(text, static_cast<short>(value));
    short number = value2;
    dataPacket->addBlob(text2, number);
    dataPacket->addShort(static_cast<short>(value3));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendAutoMatchPackage(char *text, int value, char *text2, int value2, int value3, int value4, unsigned short value5)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x38);
    dataPacket->addBlob(text, static_cast<short>(value));
    dataPacket->addShort(0xffffffff);
    dataPacket->addShort(0xffffffff);
    short number = value2;
    dataPacket->addBlob(text2, number);
    dataPacket->addInt(value3);
    dataPacket->addInt(value4);
    dataPacket->addShort(static_cast<short>(value5));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendCreateTeamPackage(short value, char *text, int value2, char *text2, int value3, int value4)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x6b);
    dataPacket->addBlob(text, static_cast<short>(value2));
    short number = value3;
    dataPacket->addBlob(text2, number);
    dataPacket->addShort(value);
    dataPacket->addInt(value4);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendJoinTeamPackage(char *text, char *text2, int value)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x6d);
    dataPacket->addBlob(text2, static_cast<short>(value));
    dataPacket->addBlob(text, XP_API_STRLEN(text));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendKickOutPackage(char *text)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x18);
    dataPacket->addShortLenString(text, static_cast<short>(XP_API_STRLEN(text)));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}


// 9mm decompilation


ConnectionLobby::ConnectionLobby(char *host, int port)
    : Connection(host, port)
{
}

extern "C" {
void XP_API_MEMSET(void *, int, unsigned int);
void XP_DEBUG_OUT(const char *, ...);
int XP_API_GET_TIME();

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

        selectResult = m_ciPhoneSocket->Recv(
            recvBuffer + m_unk_2044, m_unk_2048 - m_unk_2044);
        if (selectResult < 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive error\n");
            return -2;
        }
        if (selectResult == 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive empty\n");
            disconnect();
            return -6;
        }

        if (m_unk_2044 < m_unk_2048) {
            m_unk_2044 += selectResult;
        }
        if (m_unk_2044 == m_unk_2048) {
            m_unk_2048 = static_cast<unsigned char>(m_unk_F) << 8 | static_cast<unsigned char>(m_unk_10);
            if (m_unk_2048 > 0x1000) {
                disconnect();
                XP_DEBUG_OUT("ConnectionLobby::receiveDataLen-- error,more than 2048 ONLINE_MAX_PACKET_SIZE\n");
                return -3;
            }
            m_unk_2044 = 0;
            m_unk_204C = 1;
            m_unk_11 = 0;
            return selectResult;
        }
        if (m_unk_2044 <= m_unk_2048) {
            return selectResult;
        }

        disconnect();
        XP_DEBUG_OUT("ConnectionLobby::receiveDataLen-- error,more data\n");
        return -4;
    }

    if (m_unk_204C == 1) {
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

    selectResult = m_ciPhoneSocket->Recv(
        recvBuffer + m_unk_2044, m_unk_2048 - m_unk_2044);
    if (selectResult < 0) {
        XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive error\n");
        return -2;
    }
    if (selectResult == 0) {
        XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive empty\n");
        disconnect();
        return 0;
    }

    if (m_unk_2044 < m_unk_2048) {
        m_unk_2044 += selectResult;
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
        return selectResult;
    }
    if (m_unk_2044 <= m_unk_2048) {
        return selectResult;
    }

    disconnect();
    XP_DEBUG_OUT(
        "ConnectionLobby::receiveDataLen-- more data, step1: m_iNeedRecvDataLen = %d, m_iRecvDataBufLen = %d\n",
        m_unk_2048, m_unk_2044);
    return -4;

    }

    XP_DEBUG_OUT(
        "ConnectionLobby::receiveDataLen-- error m_iRecvStep = %d\n",
        m_unk_204C);
    return -5;
}

void ConnectionLobby::sendGetLobbyListPackage(int, int start, int count, unsigned char type, CLobbyParameterAndQuery *query, unsigned char flag, LobbyVersion version)
{
    DataPacketLobby *packet = new DataPacketLobby();
    if (version == 2)
        packet->InitMessage(0x80);
    else if (version == 1)
        packet->InitMessage(0x60);
    else
        packet->InitMessage(0xd);
    packet->addInt(start);
    packet->addByte(type);
    packet->addInt(count);
    char *buffer;
    int length;
    if (query && (length = 0, buffer = query->PackParameter(length))) {
        if (length > 0)
            packet->addQueryString(buffer, length);
        else
            packet->addByte(0);
        operator delete(buffer);
    } else {
        packet->addByte(0);
    }
    packet->addByte(flag);
    packet->packMessage();
    saveRetryData(packet);
    addOutgoingPacket(packet);
}

void ConnectionLobby::sendJoinPredefinedLobbyPackage(char *name, int nameLength, char *password, int passwordLength, int lobby, CLobbyParameterAndQuery *first, CLobbyParameterAndQuery *second)
{
    DataPacketLobby *packet = new DataPacketLobby();
    packet->InitMessage(0x67);
    packet->addBlob(name, nameLength);
    packet->addBlob(password, passwordLength);
    packet->addShort(lobby);
    char *buffer;
    int length;
    if (first) {
        length = 0;
        buffer = first->PackParameter(length);
        if (buffer) {
            packet->addQueryString(buffer, length);
            operator delete(buffer);
        } else {
            packet->addByte(0);
        }
    } else {
        packet->addByte(0);
    }
    if (second) {
        length = 0;
        buffer = second->PackParameter(length);
        if (buffer) {
            packet->addQueryString(buffer, length);
            operator delete(buffer);
        } else {
            packet->addByte(0);
        }
    } else {
        packet->addByte(0);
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
    if (m_ciPhoneSocket->Send(reinterpret_cast<char *>(m_unk_2024->getMessageBody()), m_unk_2024->getMessageLen()) < 0) {
        disconnect();
        return;
    }
    m_unk_2034 = XP_API_GET_TIME();
    DataPacket *sent = m_unk_2024;
    m_unk_2024 = sent->getNextPacket();
    delete sent;
    if (m_unk_2024) {
        sendData();
        return;
    }
    m_unk_2028 = 0;
}

void ConnectionLobby::sendGetLobbyForName(char *name, LobbyVersion version)
{
    DataPacketLobby *packet = new DataPacketLobby();
    if (version == 2)
        packet->InitMessage(0x82);
    else if (version == 1)
        packet->InitMessage(0x61);
    else
        packet->InitMessage(0x34);
    packet->addInt(0);
    packet->addByte(0);
    packet->addInt(0);
    packet->addBlob(name, XP_API_STRLEN(name));
    packet->packMessage();
    saveRetryData(packet);
    addOutgoingPacket(packet);
}

void ConnectionLobby::saveRetryData(DataPacket *packet)
{
    if (!packet)
        return;
    cleanRetryData();
    DataPacketLobby *copy = new DataPacketLobby();
    m_dataPacketLobby = copy;
    m_dataPacketLobby->setMessageBody(reinterpret_cast<unsigned char *>(packet->getMessageBody()), packet->getMessageLen());
    m_unk_2038 = XP_API_GET_TIME();
}


extern "C" {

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
                    delete queryData;
                    addedQuery = true;
                } else {
                    delete queryData;
                    packet->addByte(0);
                    addedQuery = true;
                }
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


ConnectionLobby::~ConnectionLobby()
{
}

void ConnectionLobby::sendLeaveLobbyPackage()
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x13);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendLunchLobbyGamePackage()
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x2a);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

extern "C" int XP_API_GET_RANDOM(...);
extern "C" int XP_API_GET_TIME();

void ConnectionLobby::sendEstablishConnectionPackage()
{
    m_unk_2044 = 0;
    m_unk_204C = 0;
    m_unk_2048 = 0;
    unsigned int number = XP_API_GET_RANDOM(0);
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(1);
    dataPacket->addInt(number);
    dataPacket->packMessage();
    addOutgoingPacket(dataPacket);
    m_unk_2038 = XP_API_GET_TIME();
    m_unk_2050 = XP_API_GET_TIME();
}

void ConnectionLobby::sendFinishConnectionPackage()
{
    unsigned int number = XP_API_GET_RANDOM(0);
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(3);
    dataPacket->addInt(number);
    dataPacket->packMessage();
    addOutgoingPacket(dataPacket);
    m_unk_2038 = XP_API_GET_TIME();
}

void ConnectionLobby::sendSetPlayerStatusPackage(unsigned char value)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x27);
    dataPacket->addByte(static_cast<unsigned int>(value));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendRejoinLobbyPackage(int value)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x2d);
    dataPacket->addInt(value);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendLobbyLoginPackage(long value, char *text, short value2, unsigned char value3, int value4)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x86);
    dataPacket->addInt(value);
    dataPacket->addShortLenString(text, value2);
    dataPacket->addByte(static_cast<unsigned int>(value3));
    dataPacket->addInt(value4);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

void ConnectionLobby::sendJoinLobbyPackage(int value, unsigned char value2, char *text, int value3)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0xf);
    dataPacket->addInt(value);
    dataPacket->addByte(static_cast<unsigned int>(value2));
    short number = value3;
    dataPacket->addBlob(text, number);
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}

extern "C" 

void ConnectionLobby::sendLobbyLoginPackageWithGameCenter(long value, char *text, short value2, unsigned char value3, unsigned char value4, char *text2, char *text3, int value5)
{
    DataPacket *dataPacket = new DataPacketLobby;
    dataPacket->InitMessage(0x86);
    dataPacket->addInt(value);
    dataPacket->addShortLenString(text, value2);
    dataPacket->addByte(static_cast<unsigned int>(value3));
    dataPacket->addInt(value5);
    dataPacket->addByte(static_cast<unsigned int>(value4));
    dataPacket->addShortLenString(text2, static_cast<short>(XP_API_STRLEN(text2)));
    dataPacket->addShortLenString(text3, static_cast<short>(XP_API_STRLEN(text3)));
    dataPacket->packMessage();
    saveRetryData(dataPacket);
    addOutgoingPacket(dataPacket);
}
