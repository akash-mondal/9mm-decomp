#include "game/GenericDataPacket.h"

GenericDataPacket::~GenericDataPacket()
{
    *reinterpret_cast<void **>(this) = reinterpret_cast<void *>(0x51e948);

    if (m_unk_10) {
        if (m_messageBody) {
            delete[] m_messageBody;
            m_messageBody = nullptr;
        }
    } else {
        m_messageBody = nullptr;
    }

    m_unk_8 = 0;
    m_messageLen = 0;
    m_unk_10 = false;
    m_isPacketError = false;
}
