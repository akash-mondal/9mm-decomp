#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GenericDataPacket.h"

// size 0x14
struct UDPPacket : GenericDataPacket {
    HEADER_INLINE virtual ~UDPPacket() HEADER_EMPTY_BODY // slot +0x00 0x38e20

    UDPPacket(int); // 0x38cce
    UDPPacket(unsigned char *, int); // 0x38d58
};
SIZE_IS(UDPPacket, 0x14);
