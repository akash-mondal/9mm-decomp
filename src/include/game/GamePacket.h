#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GenericDataPacket.h"

// size 0x14
struct GamePacket : GenericDataPacket {
    HEADER_INLINE virtual ~GamePacket() HEADER_EMPTY_BODY // slot +0x00 0x38e6e

    GamePacket(unsigned char *, int); // 0x38d8c
};
SIZE_IS(GamePacket, 0x14);
