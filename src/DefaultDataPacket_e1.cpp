#include "game/DefaultDataPacket.h"
#include "functions.h"
#include "globals.h"
#include "game/DataPacket.h"

void DefaultDataPacket::packMessage()
{
}

int DefaultDataPacket::getMessageLen()
{
    return m_messageLen;
}

int DefaultDataPacket::IsSendByTcp()
{
    return static_cast<unsigned int>(m_dataType == 1 || m_dataType == 3);
}

void DefaultDataPacket::setNextPacket(DataPacket *value)
{
    m_nextPacket = value;
}

DataPacket *DefaultDataPacket::getNextPacket()
{
    return m_nextPacket;
}

glitch::core::stringw *DefaultDataPacket::getMessageBody()
{
    return reinterpret_cast<glitch::core::stringw *>(&m_messageBody);
}
