#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct LeaderBoardWidget : MenuWidget {
    HEADER_INLINE virtual ~LeaderBoardWidget() HEADER_EMPTY_BODY // slot +0x00 0x503e2

    LeaderBoardWidget(); // 0x4fda8
};
SIZE_IS(LeaderBoardWidget, 0x14);
