#include "game/GenericDataPacket.h"

extern void *g_0051e948;

GenericDataPacket::~GenericDataPacket()
{
    *reinterpret_cast<void **>(this) = &g_0051e948;

    if (m_unk_10)
        delete[] m_messageBody;

    m_messageBody = nullptr;
    m_unk_8 = 0;
    m_messageLen = 0;
    m_unk_10 = false;
    m_isPacketError = false;
}
