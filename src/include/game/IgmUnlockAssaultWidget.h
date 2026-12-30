#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmUnlockAssaultWidget : MenuWidget {
    IgmUnlockAssaultWidget() : MenuWidget("widgetUnlocksassaults") {}
    HEADER_INLINE virtual ~IgmUnlockAssaultWidget() HEADER_EMPTY_BODY // slot +0x00 0x46730
};
SIZE_IS(IgmUnlockAssaultWidget, 0x14);
