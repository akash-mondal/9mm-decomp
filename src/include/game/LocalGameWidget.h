#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct LocalGameWidget : MenuWidget {
    HEADER_INLINE virtual ~LocalGameWidget() HEADER_EMPTY_BODY // slot +0x00 0x50358

    LocalGameWidget(); // 0x4fd2a
};
SIZE_IS(LocalGameWidget, 0x14);
