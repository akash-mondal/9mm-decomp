#include "game/UDPPacket.h"

UDPPacket::UDPPacket(unsigned char *message, int length)
{
    m_messageBody = message;
    m_messageLen = length;
    m_unk_8 = 13;
    m_unk_10 = false;
    m_isPacketError = false;
    if (length > 2048)
        m_isPacketError = true;
}
