#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct JoinGameWidget : MenuWidget {
    HEADER_INLINE virtual ~JoinGameWidget() HEADER_EMPTY_BODY // slot +0x00 0x503b4

    JoinGameWidget(); // 0x4fd7e
};
SIZE_IS(JoinGameWidget, 0x14);
