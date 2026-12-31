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

int DataPacketLobby::getByte(unsigned char &value)
{
    if (m_unk_C >= m_messageLen) {
        value = 0;
        return false;
    }
    value = lobby_buf(this)[m_unk_C++];
    return true;
}

int DataPacketLobby::getShort(short &value)
{
    value = 0;
    int pos = m_unk_C;
    if (pos > m_messageLen - 2) {
        return false;
    }
    value = static_cast<short>(lobby_buf(this)[pos] << 8);
    int p2 = pos + 1;
    m_unk_C = p2;
    value |= lobby_buf(this)[p2];
    m_unk_C = pos + 2;
    return true;
}

int DataPacketLobby::getInt(int &value)
{
    value = 0;
    int result = 0;
    if (m_unk_C <= m_messageLen - 4) {
        value = reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++] << 24;
        value |= reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++] << 16;
        value |= reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++] << 8;
        value |= reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++];
        result = 1;
    }
    return result;
}

int DataPacketLobby::getFloat(float &value)
{
    value = 0.0f;
    int result = 0;
    if (m_unk_C <= m_messageLen - 4) {
        unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
        bytes[0] = reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++];
        bytes[1] = reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++];
        bytes[2] = reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++];
        bytes[3] = reinterpret_cast<unsigned char *>(m_messageBody_8)[m_unk_C++];
        result = 1;
    }
    return result;
}

glitch::core::stringw *DataPacketLobby::getMessageBody()
{
    return m_messageBody_8;
}

void DataPacketLobby::packMessage()
{
    m_messageLen = m_unk_C;
    reinterpret_cast<unsigned char *>(m_messageBody_8)[0] = ((m_messageLen - 2) & 0xff00) >> 8;
    reinterpret_cast<unsigned char *>(m_messageBody_8)[1] = m_messageLen - 2;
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
    this->DataPacket::~DataPacket();
}
