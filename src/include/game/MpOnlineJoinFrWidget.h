#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MpOnlineJoinFrWidget : MenuWidget {
    HEADER_INLINE virtual ~MpOnlineJoinFrWidget() HEADER_EMPTY_BODY // slot +0x00 0x50524

    MpOnlineJoinFrWidget(); // 0x4fece
};
SIZE_IS(MpOnlineJoinFrWidget, 0x14);
