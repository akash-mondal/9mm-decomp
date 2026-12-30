#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct JoinBTWidget : MenuWidget {
    HEADER_INLINE virtual ~JoinBTWidget() HEADER_EMPTY_BODY // slot +0x00 0x506c2

    JoinBTWidget(); // 0x5001e
};
SIZE_IS(JoinBTWidget, 0x14);
