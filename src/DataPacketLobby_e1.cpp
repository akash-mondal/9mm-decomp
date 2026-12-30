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
