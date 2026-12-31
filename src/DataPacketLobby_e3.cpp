#include "game/DataPacketLobby.h"

extern "C" {
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_DEBUG_OUT(const char *, ...);
}

DataPacketLobby::DataPacketLobby()
{
    m_messageBody = 0x1000;
    m_messageBody_8 =
        reinterpret_cast<glitch::core::stringw *>(new unsigned char[0x1000]);
    XP_API_MEMSET(m_messageBody_8, 0, 0x1000);
    m_unk_C = 0;
    m_messageLen = 0;
    m_nextPacket = 0;
    m_dataType = 0;
    m_ip = 0;
    m_port = 0;
}

bool DataPacketLobby::addByte(unsigned char value)
{
    if (m_unk_C + 1 > m_messageBody && !AllocateMoreMomery())
        return false;

    unsigned char *message = reinterpret_cast<unsigned char *>(m_messageBody_8);
    int offset = m_unk_C;
    message[offset] = value;
    m_unk_C = offset + 1;
    return true;
}

void DataPacketLobby::addPacket(DataPacket *packet)
{
    int length = packet->getMessageLen();

    if (length + m_unk_C > m_messageBody && !AllocateMoreMomery()) {
        return XP_DEBUG_OUT("addPacket failed : memory leak\n", packet);
    }

    unsigned char *message = reinterpret_cast<unsigned char *>(m_messageBody_8);
    int offset = m_unk_C;
    unsigned short packetLength = static_cast<unsigned short>(length);
    message[offset] = static_cast<unsigned char>(packetLength >> 8);
    message[offset + 1] = static_cast<unsigned char>(packetLength);
    m_unk_C = offset + 2;

    glitch::core::stringw *body = packet->getMessageBody();
    message = reinterpret_cast<unsigned char *>(m_messageBody_8);
    XP_API_MEMCPY(message + m_unk_C, body, static_cast<unsigned int>(length));
    m_unk_C += length;
}

bool DataPacketLobby::addShortLenString(const char *string, short length)
{
    if (!string || length == 0)
        return false;

    int byteLength = static_cast<int>(length);
    if (byteLength + m_unk_C <= m_messageBody || AllocateMoreMomery()) {
        unsigned char *message = reinterpret_cast<unsigned char *>(m_messageBody_8);
        int offset = m_unk_C;
        unsigned short stringLength = static_cast<unsigned short>(length);
        message[offset] = static_cast<unsigned char>(stringLength >> 8);
        message[offset + 1] = static_cast<unsigned char>(stringLength);
        m_unk_C = offset + 2;
        XP_API_MEMCPY(reinterpret_cast<unsigned char *>(m_messageBody_8) + m_unk_C,
                      string, static_cast<unsigned int>(byteLength));
        m_unk_C += byteLength;
        return true;
    }
    return false;
}

bool DataPacketLobby::addQueryString(const char *string, short length)
{
    if (!string || length == 0)
        return false;

    int byteLength = static_cast<int>(length);
    if (byteLength + m_unk_C <= m_messageBody || AllocateMoreMomery()) {
        unsigned char *message = reinterpret_cast<unsigned char *>(m_messageBody_8);
        XP_API_MEMCPY(message + m_unk_C, string,
                      static_cast<unsigned int>(byteLength));
        m_unk_C += byteLength;
        return true;
    }
    return false;
}

bool DataPacketLobby::addBlob(char *blob, short length)
{
    if (!blob || length < 0)
        length = 0;

    int byteLength = static_cast<int>(length);
    if (byteLength + 2 + m_unk_C > m_messageBody && !AllocateMoreMomery())
        return false;

    addShort(length);
    if (length > 0) {
        unsigned char *message =
            reinterpret_cast<unsigned char *>(m_messageBody_8);
        XP_API_MEMCPY(message + m_unk_C, blob,
                      static_cast<unsigned int>(byteLength));
        m_unk_C += byteLength;
    }
    return true;
}

bool DataPacketLobby::addFloat(float value)
{
    if (m_unk_C + 4 > m_messageBody && !AllocateMoreMomery())
        return false;

    unsigned char *message = reinterpret_cast<unsigned char *>(m_messageBody_8);
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    int offset = m_unk_C;
    message[offset] = bytes[0];
    message[offset + 1] = bytes[1];
    message[offset + 2] = bytes[2];
    message[offset + 3] = bytes[3];
    m_unk_C = offset + 4;
    return true;
}

bool DataPacketLobby::addInt(int value)
{
    if (m_unk_C + 4 > m_messageBody && !AllocateMoreMomery())
        return false;

    unsigned char *message = reinterpret_cast<unsigned char *>(m_messageBody_8);
    unsigned int bits = static_cast<unsigned int>(value);
    int offset = m_unk_C;
    message[offset] = static_cast<unsigned char>(bits >> 24);
    message[offset + 1] = static_cast<unsigned char>(bits >> 16);
    message[offset + 2] = static_cast<unsigned char>(bits >> 8);
    message[offset + 3] = static_cast<unsigned char>(bits);
    m_unk_C = offset + 4;
    return true;
}

bool DataPacketLobby::addShort(short value)
{
    if (m_unk_C + 2 > m_messageBody && !AllocateMoreMomery())
        return false;

    unsigned char *message = reinterpret_cast<unsigned char *>(m_messageBody_8);
    unsigned short bits = static_cast<unsigned short>(value);
    int offset = m_unk_C;
    message[offset] = static_cast<unsigned char>(bits >> 8);
    message[offset + 1] = static_cast<unsigned char>(bits);
    m_unk_C = offset + 2;
    return true;
}

DataPacketLobby::~DataPacketLobby()
{
    if (m_ip) {
        operator delete(reinterpret_cast<void *>(static_cast<unsigned long>(m_ip)));
        m_ip = 0;
    }
    if (m_messageBody_8) {
        operator delete(reinterpret_cast<void *>(m_messageBody_8));
        m_messageBody_8 = 0;
    }
}

void DataPacketLobby::getPacket(DataPacket *&packet)
{
    DataPacketLobby *newPacket = new DataPacketLobby;
    packet = newPacket;

    unsigned char *message = reinterpret_cast<unsigned char *>(m_messageBody_8);
    int offset = m_unk_C;
    unsigned short length = static_cast<unsigned short>(message[offset]) << 8;
    m_unk_C = offset + 1;
    length = static_cast<unsigned short>(length | message[m_unk_C]);
    m_unk_C = offset + 2;
    short signedLength = static_cast<short>(length);
    newPacket->setMessageBody(message + m_unk_C, signedLength);
    m_unk_C += signedLength;
}

bool DataPacketLobby::addByteLenString(const char *, unsigned char)
{
    return false;
}

bool DataPacketLobby::getByteLenString(char *&, unsigned char &)
{
    return false;
}
