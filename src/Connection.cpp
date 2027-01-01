#include "game/Connection.h"
#include "game/CIPhoneSocket.h"
#include "game/DataPacket.h"
#include "game/DataPacketLobby.h"
#include "game/DefaultDataPacket.h"
#include "game/GLXPlayerSocketFactory.h"
#include "functions.h"
#include "globals.h"


extern "C" {
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_API_MEMSET(void *, int, unsigned int);
char *XP_API_STRNEW(const char *);
int XP_API_GET_TIME();
int XP_API_GET_RANDOM(char *);
void XP_DEBUG_OUT(const char *, ...);
}

extern char g_00467f20[];
extern char g_00467efc[];
extern char g_00467f5c[];
extern char g_00467f76[];

bool Connection::isConnected()
{
    return m_isConnected;
}

void Connection::cleanRetryData()
{
    if (m_dataPacketLobby) {
        delete m_dataPacketLobby;
        m_dataPacketLobby = nullptr;
    }
}

extern const char k_00467f5c[];

void Connection::addIncomingPacket(DataPacket *packet)
{
    if (!packet)
        return;

    if (!m_unk_202C)
        m_unk_202C = packet;
    else if (m_unk_2030) {
        m_unk_2030->setNextPacket(packet);
        m_unk_2030 = packet;
        return;
    }
    else
        return reinterpret_cast<void (*)(const char *, ...)>(&XP_DEBUG_OUT)("addIncomingPacket: Error!");
    m_unk_2030 = packet;
}

void Connection::addOutgoingPacket(DataPacket *packet)
{
    if (!packet)
        return;

    if (!m_isConnected) {
        delete packet;
        return;
    }

    if (!m_unk_2024) {
        m_unk_2024 = packet;
        m_unk_2028 = packet;
        sendData();
        return;
    }
    if (m_unk_2028) {
        m_unk_2028->setNextPacket(packet);
        m_unk_2028 = packet;
        return;
    }
    return reinterpret_cast<void (*)(const char *, ...)>(&XP_DEBUG_OUT)("addOutgoingPacket: Error!");
}

void Connection::sendFinishConnectionPackage()
{
    DefaultDataPacket *packet = new DefaultDataPacket();
    packet->addByte('s');
    packet->addByte('x');
    packet->packMessage();
    addOutgoingPacket(packet);
    m_unk_2038 = XP_API_GET_TIME();
}

void Connection::sendEstablishConnectionPackage()
{
    m_unk_2044 = 0;
    m_unk_204C = 0;
    m_unk_2048 = 0;

    int random = XP_API_GET_RANDOM(m_unk_2040);
    reinterpret_cast<void (*)(const char *, ...)>(&XP_DEBUG_OUT)("EstablishConnection random = %d\n", random);

    DefaultDataPacket *packet = new DefaultDataPacket();
    packet->addByte('s');
    packet->addByte('w');
    packet->addInt(random);
    packet->packMessage();
    addOutgoingPacket(packet);

    packet = new DefaultDataPacket();
    packet->addByte('s');
    packet->addByte('r');
    packet->addInt(random);
    packet->packMessage();
    addOutgoingPacket(packet);

    m_unk_2038 = XP_API_GET_TIME();
    m_unk_8 = XP_API_GET_TIME();
}

void Connection::setName(char *name)
{
    if (m_unk_2040) {
        delete m_unk_2040;
        m_unk_2040 = nullptr;
    }
    m_unk_2040 = XP_API_STRNEW(name);
}

Connection::Connection(char *host, int port)
{
    if (host)
        m_unk_201C = XP_API_STRNEW(host);
    else
        m_unk_201C = nullptr;

    m_unk_2020 = port;
    m_isConnected = false;
    m_unk_2024 = nullptr;
    m_unk_2028 = nullptr;
    m_unk_202C = nullptr;
    m_unk_2030 = nullptr;
    m_dataPacketLobby = nullptr;
    XP_API_MEMSET(&m_unk_F, 0, 0x1001);
    XP_API_MEMSET(&m_unk_1010, 0, 0x1001);
    m_unk_2034 = 0;
    m_unk_2038 = 0;
    m_unk_8 = 0;
    m_ciPhoneSocket = GLXPlayerSocketFactory::GetSocket(
        m_unk_201C, m_unk_2020, nullptr);
    m_unk_2018 = nullptr;
    m_unk_2040 = nullptr;
    m_unk_4 = 0;
    m_unk_2044 = 0;
    m_unk_204C = 0;
    m_unk_2048 = 0;
}

bool Connection::connect()
{
    if (m_unk_4 == 0) {
        if (m_unk_201C && m_unk_2020) {
            if (m_ciPhoneSocket->CreateSocket()) {
                m_unk_4 = 1;
                return false;
            }
        }
        m_unk_4 = 3;
        return false;
    }

    if (m_unk_4 != 1)
        return false;

    if (!m_ciPhoneSocket->ConnectByName(m_unk_201C, 0)) {
        if (m_ciPhoneSocket->m_unk_848 == 1)
            return false;
        if (m_ciPhoneSocket->m_unk_848 == 0)
            return false;
        m_unk_4 = 3;
        m_ciPhoneSocket->m_unk_848 = 0;
        return false;
    }

    m_isConnected = true;
    sendEstablishConnectionPackage();
    if (receiveDataLen() < 0) {
        m_unk_4 = 3;
        return false;
    }
    m_unk_2034 = XP_API_GET_TIME();
    m_unk_4 = 2;
    m_ciPhoneSocket->m_unk_848 = 0;
    return true;
}

void Connection::disconnect()
{
    m_isConnected = false;

    if (m_ciPhoneSocket) {
        m_ciPhoneSocket->CloseSocket();
        delete m_ciPhoneSocket;
        m_ciPhoneSocket = nullptr;
    }

    if (m_dataPacketLobby) {
        delete m_dataPacketLobby;
        m_dataPacketLobby = nullptr;
    }

    while (m_unk_202C) {
        DataPacket *packet = m_unk_202C;
        m_unk_202C = packet->getNextPacket();
        delete packet;
    }
    m_unk_202C = nullptr;
    m_unk_2030 = nullptr;

    while (m_unk_2024) {
        DataPacket *packet = m_unk_2024;
        m_unk_2024 = packet->getNextPacket();
        delete packet;
    }
    m_unk_2024 = nullptr;
    m_unk_2028 = nullptr;

    XP_API_MEMSET(&m_unk_F, 0, 0x1001);
    XP_API_MEMSET(&m_unk_1010, 0, 0x1001);
    m_unk_2034 = 0;
    m_unk_2038 = 0;
    m_unk_8 = 0;
}

void Connection::sendData()
{
    if (!m_unk_2024)
        return;

    if (!m_isConnected) {
        XP_DEBUG_OUT("sendData: PPP not open, disconnect.");
        disconnect();
        return;
    }

    m_unk_1010 = m_unk_2024->getMessageLen();
    int messageLen = m_unk_2024->getMessageLen();
    XP_API_MEMCPY(pad_1011, m_unk_2024->getMessageBody(), messageLen);

    if (m_ciPhoneSocket->Select(GLXPlayerSocket::XSOCKET_SELECT_FLAG_1) < 0) {
        XP_DEBUG_OUT("sendData: select error.");
        return;
    }

    if (m_ciPhoneSocket->Send(
            reinterpret_cast<char *>(&m_unk_1010), m_unk_2024->getMessageLen() + 1) < 0) {
        disconnect();
        return;
    }

    m_unk_2034 = XP_API_GET_TIME();
    DataPacket *packet = m_unk_2024;
    m_unk_2024 = packet->getNextPacket();
    delete packet;

    if (m_unk_2024) {
        sendData();
        return;
    }
    m_unk_2028 = nullptr;
}
Connection::~Connection()
{
    disconnect();
    delete m_unk_201C;
    delete m_ciPhoneSocket;
    if (m_unk_2018) {
        delete m_unk_2018;
        m_unk_2018 = nullptr;
    }
    delete m_unk_2040;
    m_unk_2040 = nullptr;
}

DataPacket *Connection::getNextIncomingPacket()
{
    int tmp1 = (((DataPacket*)m_unk_202C) != 0) != 0;
    DataPacket *dataPacket = m_unk_202C;
    if (!((char)((char)(tmp1 != 0)))) return 0; else {
    }
    DataPacket *dataPacket2 = dataPacket->getNextPacket();
    m_unk_202C = dataPacket2;
    if (dataPacket == m_unk_2030) m_unk_2030 = dataPacket2;
    dataPacket->setNextPacket(0);
    return dataPacket;
}


extern "C" {
void XP_API_MEMSET(void *, int, unsigned int);
void XP_DEBUG_OUT(const char *, ...);
}

int Connection::receiveDataLen()
{
    int result;
    if (m_unk_204C == 0) {
        m_unk_2048 = 1;

        char *recvBuffer = reinterpret_cast<char *>(&m_unk_F);
        if (m_unk_2044 == 0) {
            XP_API_MEMSET(&m_unk_F, 0, 0x1001);
        }

        result = m_ciPhoneSocket->Select(
            GLXPlayerSocket::XSOCKET_SELECT_FLAG_0);
        if (result < 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, select error\n");
            result = -1;
        } else if (!m_ciPhoneSocket->IsReadyForRW()) {
        } else {
            result = m_ciPhoneSocket->Recv(
                recvBuffer + m_unk_2044, m_unk_2048 - m_unk_2044);
            if (result < 0) {
                XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive error\n");
                result = -2;
            } else if (result == 0) {
                disconnect();
                XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive empty\n");
            } else {
                if (m_unk_2044 < m_unk_2048) {
                    m_unk_2044 += result;
                }
                if (m_unk_2044 == m_unk_2048) {
                    m_unk_2048 = m_unk_F;
                    m_unk_2044 = 0;
                    m_unk_204C = 1;
                } else if (m_unk_2044 > m_unk_2048) {
                    disconnect();
                    XP_DEBUG_OUT("Connection::receiveDataLen-- error,more data\n");
                    result = -4;
                }
            }
        }
    } else if (m_unk_204C == 1) {
        char *recvBuffer = reinterpret_cast<char *>(&m_unk_F);
        if (m_unk_2044 == 0) {
            XP_API_MEMSET(&m_unk_F, 0, 0x1001);
        }

        result = m_ciPhoneSocket->Select(
            GLXPlayerSocket::XSOCKET_SELECT_FLAG_0);
        if (result < 0) {
            XP_DEBUG_OUT("Connection::receiveDataLen-- error, select error\n");
            result = -1;
        } else if (!m_ciPhoneSocket->IsReadyForRW()) {
        } else {
            int length = m_ciPhoneSocket->Recv(
                recvBuffer + m_unk_2044, m_unk_2048 - m_unk_2044);
            if (length < 0) {
                XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive error\n");
                result = -2;
            } else if (length == 0) {
                disconnect();
                XP_DEBUG_OUT("Connection::receiveDataLen-- error, receive empty\n");
                result = 0;
            } else {
                result = length;
                if (m_unk_2044 < m_unk_2048) {
                    m_unk_2044 += length;
                }
                if (m_unk_2044 == m_unk_2048) {
                    DefaultDataPacket *packet = new DefaultDataPacket();
                    packet->setMessageBody(
                        reinterpret_cast<unsigned char *>(&m_unk_F), m_unk_2044);
                    addIncomingPacket(packet);
                    XP_API_MEMSET(&m_unk_F, 0, 0x80);
                    m_unk_2044 = 0;
                    m_unk_204C = 0;
                    m_unk_2048 = 0;
                } else if (m_unk_2044 > m_unk_2048) {
                    disconnect();
                    XP_DEBUG_OUT(
                        "Connection::receiveDataLen-- more data, step1: m_iNeedRecvDataLen = %d, m_iRecvDataBufLen = %d\n",
                        m_unk_2048, m_unk_2044);
                    result = -4;
                }
            }
        }
    } else {
        XP_DEBUG_OUT(
            "Connection::receiveDataLen-- error m_iRecvStep = %d\n",
            m_unk_204C);
        result = -5;
    }
    return result;
}
