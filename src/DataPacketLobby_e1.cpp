#include "game/DataPacketLobby.h"
#include "game/DataPacket.h"
#include "functions.h"
#include "globals.h"

void DataPacketLobby::setNextPacket(DataPacket *value)
{
    m_nextPacket = value;
}

DataPacket *DataPacketLobby::getNextPacket()
{
    return m_nextPacket;
}

void DataPacketLobby::InitMMOMessage(short value)
{
    addShort(value);
}

int DataPacketLobby::getMessageLen()
{
    return m_messageLen;
}

int DataPacketLobby::IsSendByTcp()
{
    return static_cast<unsigned int>(m_dataType == 1 || m_dataType == 3);
}

int DataPacketLobby::GetMMOMessageType()
{
    short number = 0;
    getShort(*&number);
    return number;
}

void DataPacketLobby::InitMessage(int value)
{
    addByte(1);
    addByte(2);
    addInt(value);
}
