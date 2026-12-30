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
