// 9mm decompilation
#include "game/ConnectionLobby.h"
#include "game/CIPhoneSocket.h"
#include "game/CLobbyParameterAndQuery.h"
#include "game/DataPacketLobby.h"

ConnectionLobby::~ConnectionLobby()
{
}

ConnectionLobby::ConnectionLobby(char *host, int port)
    : Connection(host, port)
{
}

extern "C" {
void XP_API_MEMSET(void *, int, unsigned int);
void XP_DEBUG_OUT(const char *, ...);
int XP_API_GET_TIME();
int XP_API_STRLEN(const char *);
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
            received = recvResult + received;
            m_unk_2044 = received;
        }
        if (received == m_unk_2048) {
            m_unk_2048 = static_cast<unsigned char>(m_unk_F) << 8 | static_cast<unsigned char>(m_unk_10);
            if (m_unk_2048 > 0x1000) {
                disconnect();
                XP_DEBUG_OUT("ConnectionLobby::receiveDataLen-- error,more than 2048 ONLINE_MAX_PACKET_SIZE\n");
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
        received = recvResult + received;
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
    } else {
        if (m_ciPhoneSocket->Select(GLXPlayerSocket::XSOCKET_SELECT_FLAG_1) < 0) {
            XP_DEBUG_OUT("sendData: select error.");
            return;
        }
        const int length = m_unk_2024->getMessageLen();
        char *message = reinterpret_cast<char *>(m_unk_2024->getMessageBody());
        if (m_ciPhoneSocket->Send(message, length) >= 0) {
            m_unk_2034 = XP_API_GET_TIME();
            DataPacket *sent = m_unk_2024;
            m_unk_2024 = sent->getNextPacket();
            delete sent;
            if (!m_unk_2024) {
                m_unk_2028 = 0;
                return;
            }
            sendData();
            return;
        }
    }
    disconnect();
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
    const int length = packet->getMessageLen();
    unsigned char *body = reinterpret_cast<unsigned char *>(packet->getMessageBody());
    m_dataPacketLobby->setMessageBody(body, length);
    m_unk_2038 = XP_API_GET_TIME();
}
