// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/DataPacketLobby.h"
#include <cstring>

static inline unsigned char *lobby_buf(DataPacketLobby *p)
{
    return reinterpret_cast<unsigned char *>(p->m_messageBody_8);
}

unsigned int DataPacketLobby::GetMessageType()
{
    int value = 0;
    getInt(value);
    return static_cast<unsigned int>(value);
}

bool DataPacketLobby::getByte(unsigned char &value)
{
    if (m_unk_C < m_messageLen) {
        value = lobby_buf(this)[m_unk_C++];
        return true;
    }
    value = 0;
    return false;
}

bool DataPacketLobby::getShort(short &value)
{
    value = 0;
    if (m_unk_C + 2 > m_messageLen) {
        return false;
    }
    unsigned char *buf = lobby_buf(this);
    value = static_cast<short>((buf[m_unk_C] << 8) | buf[m_unk_C + 1]);
    m_unk_C += 2;
    return true;
}

bool DataPacketLobby::getInt(int &value)
{
    value = 0;
    if (m_unk_C + 4 > m_messageLen) {
        return false;
    }
    unsigned char *buf = lobby_buf(this);
    unsigned int bits = (static_cast<unsigned int>(buf[m_unk_C]) << 24) |
                        (static_cast<unsigned int>(buf[m_unk_C + 1]) << 16) |
                        (static_cast<unsigned int>(buf[m_unk_C + 2]) << 8) |
                        static_cast<unsigned int>(buf[m_unk_C + 3]);
    value = static_cast<int>(bits);
    m_unk_C += 4;
    return true;
}

bool DataPacketLobby::getFloat(float &value)
{
    value = 0.0f;
    if (m_unk_C + 4 > m_messageLen) {
        return false;
    }
    unsigned char *buf = lobby_buf(this);
    unsigned int bits = static_cast<unsigned int>(buf[m_unk_C]) |
                        (static_cast<unsigned int>(buf[m_unk_C + 1]) << 8) |
                        (static_cast<unsigned int>(buf[m_unk_C + 2]) << 16) |
                        (static_cast<unsigned int>(buf[m_unk_C + 3]) << 24);
    std::memcpy(&value, &bits, sizeof(value));
    m_unk_C += 4;
    return true;
}

glitch::core::stringw *DataPacketLobby::getMessageBody()
{
    return m_messageBody_8;
}

void DataPacketLobby::packMessage()
{
    m_messageLen = m_unk_C;
    unsigned short body = static_cast<unsigned short>(m_messageLen - 2);
    unsigned char *buf = lobby_buf(this);
    buf[0] = static_cast<unsigned char>(body >> 8);
    buf[1] = static_cast<unsigned char>(body);
}

DataPacketLobby::~DataPacketLobby()
{
    void **ip = reinterpret_cast<void **>(reinterpret_cast<char *>(this) + 0x1c);
    if (*ip) {
        ::operator delete(*ip);
        *ip = 0;
    }
    if (m_messageBody_8) {
        ::operator delete(m_messageBody_8);
        m_messageBody_8 = 0;
    }
}
