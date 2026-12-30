#include "game/Connection.h"
#include "game/CIPhoneSocket.h"
#include "game/DataPacket.h"
#include "game/DataPacketLobby.h"
#include "game/DefaultDataPacket.h"
#include "game/GLXPlayerSocketFactory.h"

extern "C" {
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_API_MEMSET(void *, int, unsigned int);
char *XP_API_STRNEW(const char *);
int XP_API_GET_TIME();
int XP_API_GET_RANDOM(char *);
void XP_DEBUG_OUT(const char *);
}

extern char g_00467f20[];
extern char g_00467efc[];
extern char g_00467f5c[];
extern char g_00467f76[];
extern char vt_0052bc88[];

DataPacket *Connection::getNextIncomingPacket()
{
    DataPacket *packet = m_unk_202C;
    if (!packet)
        return nullptr;

    DataPacket *next = packet->getNextPacket();
    m_unk_202C = next;
    if (packet == m_unk_2030)
        m_unk_2030 = next;
    packet->setNextPacket(nullptr);
    return packet;
}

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

void Connection::addIncomingPacket(DataPacket *packet)
{
    if (!packet)
        return;

    if (!m_unk_202C) {
        m_unk_202C = packet;
    } else {
        if (!m_unk_2030) {
            return reinterpret_cast<void (*)(const char *, ...)>(&XP_DEBUG_OUT)(g_00467f5c, packet);
        }
        m_unk_2030->setNextPacket(packet);
    }
    m_unk_2030 = packet;
}

void Connection::addOutgoingPacket(DataPacket *packet)
{
    if (!packet)
        return;

    if (m_isConnected) {
        if (!m_unk_2024) {
            m_unk_2024 = packet;
            m_unk_2028 = packet;
            sendData();
            return;
        }
        if (!m_unk_2028) {
            return reinterpret_cast<void (*)(const char *, ...)>(&XP_DEBUG_OUT)(g_00467f76, packet);
        }
        m_unk_2028->setNextPacket(packet);
        m_unk_2028 = packet;
        return;
    }

    delete packet;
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
    *reinterpret_cast<void **>(this) = vt_0052bc88;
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
        if (!m_unk_201C || !m_unk_2020 || !m_ciPhoneSocket->CreateSocket()) {
            m_unk_4 = 3;
            return false;
        }
        m_unk_4 = 1;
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
    if (receiveDataLen() >= 0) {
        m_unk_2034 = XP_API_GET_TIME();
        m_unk_4 = 2;
        m_ciPhoneSocket->m_unk_848 = 0;
        return true;
    }

    m_unk_4 = 3;
    return false;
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

#pragma GCC optimize("O2")
void Connection::sendData()
{
    if (!m_unk_2024)
        return;

    if (m_isConnected) {
        m_unk_1010 = m_unk_2024->getMessageLen();
        int messageLen = m_unk_2024->getMessageLen();
        XP_API_MEMCPY(pad_1011, m_unk_2024->getMessageBody(), messageLen);

        if (m_ciPhoneSocket->Select(
                GLXPlayerSocket::XSOCKET_SELECT_FLAG_1) < 0) {
            reinterpret_cast<void (*)(const char *, ...)>(&XP_DEBUG_OUT)(g_00467f20);
            return;
        }

        int sendLen = m_unk_2024->getMessageLen() + 1;
        if (m_ciPhoneSocket->Send(
                reinterpret_cast<char *>(&m_unk_1010), sendLen) >= 0) {
            m_unk_2034 = XP_API_GET_TIME();
            DataPacket *packet = m_unk_2024;
            m_unk_2024 = packet->getNextPacket();
            delete packet;

            if (m_unk_2024)
                sendData();
            else
                m_unk_2028 = nullptr;
            return;
        }
    } else {
        reinterpret_cast<void (*)(const char *, ...)>(&XP_DEBUG_OUT)(g_00467efc);
    }

    disconnect();
}
#pragma GCC reset_options

Connection::~Connection()
{
    *reinterpret_cast<void **>(this) = vt_0052bc88;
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
