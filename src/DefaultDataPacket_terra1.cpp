// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/DefaultDataPacket.h"
#include <cstring>

static inline unsigned char *packet_body(DefaultDataPacket *p)
{
    return reinterpret_cast<unsigned char *>(&p->m_messageBody);
}

bool DefaultDataPacket::addByte(unsigned char value)
{
    if (m_messageLen >= 4096) {
        return false;
    }
    packet_body(this)[m_messageLen++] = value;
    return true;
}

bool DefaultDataPacket::getByte(unsigned char &value)
{
    if (m_unk_1004 < m_messageLen) {
        value = packet_body(this)[m_unk_1004++];
        return true;
    }
    value = 0;
    return false;
}

bool DefaultDataPacket::addShort(short value)
{
    if (m_messageLen > 4094) {
        return false;
    }
    unsigned char *body = packet_body(this);
    unsigned short bits = static_cast<unsigned short>(value);
    body[m_messageLen++] = static_cast<unsigned char>(bits >> 8);
    body[m_messageLen++] = static_cast<unsigned char>(bits);
    return true;
}

bool DefaultDataPacket::getShort(short &value)
{
    value = 0;
    if (m_messageLen - 1 <= m_unk_1004) {
        return false;
    }
    unsigned char *body = packet_body(this);
    unsigned short hi = body[m_unk_1004++];
    unsigned short lo = body[m_unk_1004++];
    value = static_cast<short>((hi << 8) | lo);
    return true;
}

bool DefaultDataPacket::addInt(int value)
{
    if (m_messageLen > 4092) {
        return false;
    }
    unsigned char *body = packet_body(this);
    unsigned int bits = static_cast<unsigned int>(value);
    body[m_messageLen++] = static_cast<unsigned char>(bits >> 24);
    body[m_messageLen++] = static_cast<unsigned char>(bits >> 16);
    body[m_messageLen++] = static_cast<unsigned char>(bits >> 8);
    body[m_messageLen++] = static_cast<unsigned char>(bits);
    return true;
}

bool DefaultDataPacket::getInt(int &value)
{
    value = 0;
    if (m_messageLen - 3 <= m_unk_1004) {
        return false;
    }
    unsigned char *body = packet_body(this);
    unsigned int bits = (static_cast<unsigned int>(body[m_unk_1004]) << 24) |
                        (static_cast<unsigned int>(body[m_unk_1004 + 1]) << 16) |
                        (static_cast<unsigned int>(body[m_unk_1004 + 2]) << 8) |
                        static_cast<unsigned int>(body[m_unk_1004 + 3]);
    m_unk_1004 += 4;
    value = static_cast<int>(bits);
    return true;
}

bool DefaultDataPacket::addFloat(float value)
{
    if (m_messageLen > 4092) {
        return false;
    }
    unsigned char *body = packet_body(this);
    unsigned int bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    body[m_messageLen++] = static_cast<unsigned char>(bits);
    body[m_messageLen++] = static_cast<unsigned char>(bits >> 8);
    body[m_messageLen++] = static_cast<unsigned char>(bits >> 16);
    body[m_messageLen++] = static_cast<unsigned char>(bits >> 24);
    return true;
}

bool DefaultDataPacket::getFloat(float &value)
{
    value = 0.0f;
    if (m_messageLen - 3 <= m_unk_1004) {
        return false;
    }
    unsigned char *body = packet_body(this);
    unsigned int bits = static_cast<unsigned int>(body[m_unk_1004]) |
                        (static_cast<unsigned int>(body[m_unk_1004 + 1]) << 8) |
                        (static_cast<unsigned int>(body[m_unk_1004 + 2]) << 16) |
                        (static_cast<unsigned int>(body[m_unk_1004 + 3]) << 24);
    m_unk_1004 += 4;
    std::memcpy(&value, &bits, sizeof(value));
    return true;
}

extern "C" void *XP_API_MEMCPY(void *dst, const void *src, unsigned int n);

DefaultDataPacket::~DefaultDataPacket()
{
    if (m_ip) {
        ::operator delete(reinterpret_cast<void *>(m_ip));
        m_ip = 0;
    }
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
