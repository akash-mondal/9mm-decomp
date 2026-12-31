#include "game/DataPacket.h"
#include "functions.h"
#include "globals.h"

int DataPacket::addBlob(char *, short)
{
    return false;
}

int DataPacket::getBlob(char *&, short &)
{
    return false;
}

void DataPacket::InitMessage(int)
{
}

unsigned int DataPacket::GetMessageType()
{
    return 0xffffffffu;
}

void DataPacket::InitMMOMessage(short)
{
}

int DataPacket::GetMMOMessageType()
{
    return -1;
}

DEFINED_IN_HEADER(DataPacket::~DataPacket() {})
