#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct LevelsWidget : MenuWidget {
    HEADER_INLINE virtual ~LevelsWidget() HEADER_EMPTY_BODY // slot +0x00 0x50272

    LevelsWidget(); // 0x4fc58
};
SIZE_IS(LevelsWidget, 0x14);
