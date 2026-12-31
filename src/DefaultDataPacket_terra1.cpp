// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/DefaultDataPacket.h"
#include <cstring>

static inline unsigned char *packet_body(DefaultDataPacket *p)
{
    return reinterpret_cast<unsigned char *>(&p->m_messageBody);
}

int DefaultDataPacket::addByte(unsigned char value)
{
    if (m_messageLen >= 4096) {
        return false;
    }
    packet_body(this)[m_messageLen++] = value;
    return true;
}

int DefaultDataPacket::getByte(unsigned char &value)
{
    if (m_unk_1004 < m_messageLen) {
        value = packet_body(this)[m_unk_1004++];
        return true;
    }
    value = 0;
    return false;
}

int DefaultDataPacket::addShort(short value)
{
    if (m_messageLen > 4094)
        return 0;
    packet_body(this)[m_messageLen++] = (value & 0xff00) >> 8;
    packet_body(this)[m_messageLen++] = value;
    return 1;
}

int DefaultDataPacket::getShort(short &value)
{
    value = 0;
    int result = 0;
    if (m_unk_1004 <= m_messageLen - 2) {
        unsigned char *body = packet_body(this);
        value = body[m_unk_1004++] << 8;
        value |= body[m_unk_1004++];
        result = 1;
    }
    return result;
}

int DefaultDataPacket::addInt(int value)
{
    if (m_messageLen > 4092)
        return 0;
    packet_body(this)[m_messageLen++] = static_cast<unsigned int>(value) >> 24;
    packet_body(this)[m_messageLen++] = static_cast<unsigned int>(value) >> 16;
    packet_body(this)[m_messageLen++] = (value & 0xff00) >> 8;
    packet_body(this)[m_messageLen++] = value;
    return 1;
}

int DefaultDataPacket::getInt(int &value)
{
    value = 0;
    int result = 0;
    if (m_unk_1004 <= m_messageLen - 4) {
        unsigned char *body = packet_body(this);
        value = body[m_unk_1004++] << 24;
        value |= body[m_unk_1004++] << 16;
        value |= body[m_unk_1004++] << 8;
        value |= body[m_unk_1004++];
        result = 1;
    }
    return result;
}

int DefaultDataPacket::addFloat(float value)
{
    if (m_messageLen > 4092)
        return 0;
    packet_body(this)[m_messageLen++] = reinterpret_cast<const unsigned char *>(&value)[0];
    packet_body(this)[m_messageLen++] = reinterpret_cast<const unsigned char *>(&value)[1];
    packet_body(this)[m_messageLen++] = reinterpret_cast<const unsigned char *>(&value)[2];
    packet_body(this)[m_messageLen++] = reinterpret_cast<const unsigned char *>(&value)[3];
    return 1;
}

int DefaultDataPacket::getFloat(float &value)
{
    value = 0.0f;
    int result = 0;
    if (m_unk_1004 <= m_messageLen - 4) {
        const unsigned char *body = packet_body(this) + m_unk_1004;
        unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
        bytes[0] = body[0];
        bytes[1] = body[1];
        bytes[2] = body[2];
        bytes[3] = body[3];
        m_unk_1004 += 4;
        result = 1;
    }
    return result;
}

extern "C" void *XP_API_MEMCPY(void *dst, const void *src, unsigned int n);

DefaultDataPacket::~DefaultDataPacket()
{
    if (m_ip) {
        ::operator delete(reinterpret_cast<void *>(m_ip));
        m_ip = 0;
    }
    this->DataPacket::~DataPacket();
}

void DefaultDataPacket::addPacket(DataPacket *packet)
{
    int length = packet->getMessageLen();
    int offset = m_messageLen;
    unsigned char *body = packet_body(this);
    body[offset] = static_cast<unsigned char>((length >> 8) & 0xff);
    body[offset + 1] = static_cast<unsigned char>(length & 0xff);
    m_messageLen = offset + 2;
    const void *src = packet->getMessageBody();
    XP_API_MEMCPY(body + m_messageLen, src, static_cast<unsigned int>(length));
    m_messageLen += length;
}
