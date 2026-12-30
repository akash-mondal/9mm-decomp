#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmUnlockSmgsWidget : MenuWidget {
    IgmUnlockSmgsWidget() : MenuWidget("widgetUnlockssmgs") {}
    HEADER_INLINE virtual ~IgmUnlockSmgsWidget(); // slot +0x00 0x4677e
};
SIZE_IS(IgmUnlockSmgsWidget, 0x14);
