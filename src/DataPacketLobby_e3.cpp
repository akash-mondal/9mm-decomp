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

int DataPacketLobby::addByte(unsigned char value)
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
    if (length + m_unk_C > m_messageBody && !AllocateMoreMomery())
        return XP_DEBUG_OUT("addPacket failed : memory leak\n", packet);
    reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++] = (length & 0xff00) >> 8;
    reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++] = length;
    XP_API_MEMCPY(reinterpret_cast<unsigned char *>(m_messageBody_8) + m_unk_C, packet->getMessageBody(), length);
    m_unk_C += length;
}

int DataPacketLobby::addShortLenString(const char *string, short length)
{
    if (string && length != 0 && (length + m_unk_C <= m_messageBody || AllocateMoreMomery())) {
        int offset = m_unk_C;
        reinterpret_cast<unsigned char *>(m_messageBody_8)[offset] = static_cast<unsigned char>((length & 0xff00) >> 8);
        reinterpret_cast<unsigned char *>(m_messageBody_8)[offset + 1] = static_cast<unsigned char>(length);
        m_unk_C = offset + 2;
        XP_API_MEMCPY(reinterpret_cast<unsigned char *>(m_messageBody_8) + m_unk_C, string, length);
        m_unk_C += length;
        return 1;
    }
    return 0;
}

int DataPacketLobby::addQueryString(const char *string, short length)
{
    if (!string || length == 0)
        return false;

    int byteLength = static_cast<int>(length);
    if (byteLength + m_unk_C <= m_messageBody || AllocateMoreMomery()) {
        XP_API_MEMCPY(reinterpret_cast<unsigned char *>(m_messageBody_8) + m_unk_C, string,
                      static_cast<unsigned int>(byteLength));
        m_unk_C += byteLength;
        return true;
    }
    return false;
}

int DataPacketLobby::addBlob(char *blob, short length)
{
    if (!blob || length < 0)
        length = 0;
    int result = 0;
    if (length + 2 + m_unk_C <= m_messageBody || AllocateMoreMomery()) {
        addShort(length);
        if (length > 0) {
            XP_API_MEMCPY(reinterpret_cast<unsigned char *>(m_messageBody_8) + m_unk_C, blob, length);
            m_unk_C += length;
        }
        result = 1;
    }
    return result;
}

int DataPacketLobby::addFloat(float value)
{
    if (m_unk_C + 4 > m_messageBody && !AllocateMoreMomery())
        return 0;
    reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C] = reinterpret_cast<const unsigned char *>(&value)[0];
    reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C + 1] = reinterpret_cast<const unsigned char *>(&value)[1];
    reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C + 2] = reinterpret_cast<const unsigned char *>(&value)[2];
    reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C + 3] = reinterpret_cast<const unsigned char *>(&value)[3];
    m_unk_C += 4;
    return 1;
}

int DataPacketLobby::addInt(int value)
{
    if (m_unk_C + 4 > m_messageBody && !AllocateMoreMomery())
        return 0;
    reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++] = static_cast<unsigned int>(value) >> 24;
    reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++] = static_cast<unsigned int>(value) >> 16;
    reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++] = (value & 0xff00) >> 8;
    reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++] = value;
    return 1;
}

int DataPacketLobby::addShort(short value)
{
    if (m_unk_C + 2 > m_messageBody && !AllocateMoreMomery())
        return 0;
    int offset = m_unk_C;
    reinterpret_cast<unsigned char *>(m_messageBody_8)[offset] = (value & 0xff00) >> 8;
    reinterpret_cast<unsigned char *>(m_messageBody_8)[offset + 1] = static_cast<unsigned char>(value);
    m_unk_C = offset + 2;
    return 1;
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
    packet = new DataPacketLobby;
    short length = reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++] << 8;
    length |= reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++];
    packet->setMessageBody(reinterpret_cast<unsigned char *>(m_messageBody_8) + m_unk_C, length);
    m_unk_C += length;
}

int DataPacketLobby::addByteLenString(const char *, unsigned char)
{
    return false;
}

int DataPacketLobby::getByteLenString(char *&, unsigned char &)
{
    return false;
}
