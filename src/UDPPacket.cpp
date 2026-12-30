#include "game/UDPPacket.h"

UDPPacket::UDPPacket(int length)
{
    m_messageBody = new unsigned char[length];
    memset(m_messageBody, 0, length);
    m_unk_8 = 0xd;
    m_messageLen = length;
    m_unk_10 = true;
    m_isPacketError = false;
    if (length > 0x800)
        m_isPacketError = true;
}

UDPPacket::~UDPPacket()
{
}
