#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct OnlineGameWidget : MenuWidget {
    HEADER_INLINE virtual ~OnlineGameWidget() HEADER_EMPTY_BODY // slot +0x00 0x502fc

    OnlineGameWidget(); // 0x4fcd6
};
SIZE_IS(OnlineGameWidget, 0x14);
