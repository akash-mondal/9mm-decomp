#include "game/DataPacket.h"
#include "functions.h"
#include "globals.h"

extern char vt_0052bda0[];

extern "C" void DataPacket_Destructor(DataPacket *self);
#pragma redefine_extname DataPacket_Destructor __ZN10DataPacketD1Ev

bool DataPacket::addBlob(char *, short)
{
    return false;
}

bool DataPacket::getBlob(char *&, short &)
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

extern "C" void DataPacket_Destructor(DataPacket *self)
{
    void *vtable = vt_0052bda0 + 8;
    __builtin_memcpy(self, &vtable, sizeof(vtable));
}

DEFINED_IN_HEADER(DataPacket::~DataPacket() {})
