#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MpOnlineJoin : MenuWidget {
    HEADER_INLINE virtual ~MpOnlineJoin() HEADER_EMPTY_BODY // slot +0x00 0x504f6

    MpOnlineJoin(); // 0x4fe7a
};
SIZE_IS(MpOnlineJoin, 0x14);
