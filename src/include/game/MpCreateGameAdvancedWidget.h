#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct MpCreateGameAdvancedWidget : MenuWidget {
    HEADER_INLINE virtual ~MpCreateGameAdvancedWidget() HEADER_EMPTY_BODY // slot +0x00 0x50410

    MpCreateGameAdvancedWidget(); // 0x4fdd2
};
SIZE_IS(MpCreateGameAdvancedWidget, 0x14);
