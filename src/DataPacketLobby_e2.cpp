#include "game/DataPacketLobby.h"

extern "C" {
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_API_MEMSET(void *, int, unsigned int);
char *XP_API_STRNEW(const char *);
}

bool DataPacketLobby::IsSendByUdp()
{
    return m_dataType == 2;
}

int DataPacketLobby::getDataType()
{
    return m_dataType;
}

void DataPacketLobby::setDataType(int dataType)
{
    m_dataType = dataType;
}

int DataPacketLobby::getPort()
{
    return m_port;
}

void DataPacketLobby::setPort(int port)
{
    m_port = port;
}

int DataPacketLobby::getIP()
{
    return m_ip;
}

int DataPacketLobby::String2Packet(char *packet, int length)
{
    int offset = m_unk_C;
    short bodyLength = static_cast<short>(
        (static_cast<unsigned char>(packet[offset]) << 8) |
        static_cast<unsigned char>(packet[offset + 1]));
    m_unk_C = offset + 2;

    int totalLength = static_cast<int>(bodyLength) + 2;
    if (totalLength <= length) {
        setMessageBody(reinterpret_cast<unsigned char *>(packet + 2), bodyLength);
        return totalLength;
    }
    return -1;
}

void DataPacketLobby::Packet2String(char *packet, int &packetLength)
{
    packet[0] =
        static_cast<char>(static_cast<unsigned int>(m_messageLen) >> 8);
    packet[1] = static_cast<char>(m_messageLen);
    packetLength = 2;
    XP_API_MEMCPY(packet + 2, m_messageBody_8, m_messageLen);
    packetLength += m_messageLen;
}

void DataPacketLobby::setMessageBody(unsigned char *messageBody, int length)
{
    XP_API_MEMCPY(m_messageBody_8, messageBody, length);
    m_messageLen = length;
    m_unk_C = 0;
}

void DataPacketLobby::setIP(char *ip)
{
    if (m_ip) {
        operator delete(reinterpret_cast<void *>(static_cast<unsigned long>(m_ip)));
        m_ip = 0;
    }
    m_ip = static_cast<int>(reinterpret_cast<unsigned long>(XP_API_STRNEW(ip)));
}

bool DataPacketLobby::getShortLenString(char *&string, short &length)
{
    length = 0;
    int offset = m_unk_C;
    unsigned char *message = reinterpret_cast<unsigned char *>(m_messageBody_8);
    length = static_cast<short>(
        static_cast<unsigned short>(message[offset]) << 8);
    m_unk_C = offset + 1;
    length = static_cast<short>(
        static_cast<unsigned short>(length) |
        static_cast<unsigned short>(message[offset + 1]));
    m_unk_C = offset + 2;

    int stringLength = static_cast<int>(length);
    if (m_messageLen - stringLength < m_unk_C)
        return false;

    if (length == 0) {
        string = 0;
        return false;
    }

    string = new char[stringLength + 1];
    XP_API_MEMCPY(string, message + m_unk_C,
                  static_cast<unsigned int>(stringLength));
    string[stringLength] = 0;
    m_unk_C += stringLength;
    return true;
}

bool DataPacketLobby::getBlob(char *&blob, short &length)
{
    if (!getShort(length) || length < 0) {
        blob = 0;
        length = 0;
        return false;
    }

    int remaining = static_cast<int>(
        static_cast<unsigned int>(m_messageBody) -
        static_cast<unsigned int>(length));
    if (m_unk_C > remaining) {
        blob = 0;
        length = 0;
        return false;
    }

    blob = new char[static_cast<int>(length) + 1];
    blob[length] = 0;
    if (length > 0) {
        unsigned char *message =
            reinterpret_cast<unsigned char *>(m_messageBody_8);
        XP_API_MEMCPY(blob, message + m_unk_C,
                      static_cast<unsigned int>(length));
        m_unk_C += length;
    }
    return true;
}

bool DataPacketLobby::AllocateMoreMomery()
{
    int newCapacity = m_messageBody * 2;
    unsigned char *newMessageBody = new unsigned char[newCapacity];
    if (!newMessageBody)
        return false;

    XP_API_MEMSET(newMessageBody, 0, newCapacity);
    XP_API_MEMCPY(newMessageBody, m_messageBody_8, m_unk_C);

    if (m_messageBody_8) {
        operator delete(m_messageBody_8);
        m_messageBody_8 = 0;
    }
    m_messageBody_8 =
        reinterpret_cast<glitch::core::stringw *>(newMessageBody);
    m_messageBody = newCapacity;
    return true;
}

DataPacketLobby::DataPacketLobby()
{
    m_ip = 0;
    m_port = 0;
    m_messageLen = 0;
    m_unk_C = 2;
    m_nextPacket = 0;
    m_dataType = 1;
    m_messageBody = 0x1000;
    m_messageBody_8 =
        reinterpret_cast<glitch::core::stringw *>(new unsigned char[0x1000]);
    XP_API_MEMSET(m_messageBody_8, 0, m_messageBody);
}
