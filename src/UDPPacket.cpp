#include "game/UDPPacket.h"

extern void *g_00514568;

UDPPacket::UDPPacket(int length)
{
    *reinterpret_cast<void **>(this) = reinterpret_cast<char *>(g_00514568) + 8;
    m_messageBody = new unsigned char[length];
    memset(m_messageBody, 0, length);
    m_unk_8 = 0xd;
    m_messageLen = length;
    m_unk_10 = true;
    m_isPacketError = false;
    if (length > 0x800)
        m_isPacketError = true;
}

UDPPacket::UDPPacket(unsigned char *messageBody, int length)
{
    *reinterpret_cast<void * volatile *>(this) = reinterpret_cast<char *>(g_00514568) + 8;
    m_messageBody = messageBody;
    m_messageLen = length;
    m_unk_8 = 0xd;
    m_unk_10 = false;
    m_isPacketError = length >= 0x801;
}

UDPPacket::~UDPPacket()
{
    *reinterpret_cast<void **>(this) = reinterpret_cast<char *>(g_00514568) + 8;
}
