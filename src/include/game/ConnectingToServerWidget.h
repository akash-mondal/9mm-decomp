#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct ConnectingToServerWidget : MenuWidget {
    HEADER_INLINE virtual ~ConnectingToServerWidget() HEADER_EMPTY_BODY // slot +0x00 0x505dc

    ConnectingToServerWidget(); // 0x4ff76
};
SIZE_IS(ConnectingToServerWidget, 0x14);
