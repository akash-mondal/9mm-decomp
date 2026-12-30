#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MultiplayerWidget : MenuWidget {
    HEADER_INLINE virtual ~MultiplayerWidget() HEADER_EMPTY_BODY // slot +0x00 0x502a0

    MultiplayerWidget(); // 0x4fc82
};
SIZE_IS(MultiplayerWidget, 0x14);
