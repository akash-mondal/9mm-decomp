#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmUnlockWidget : MenuWidget {
    IgmUnlockWidget() : MenuWidget("widgetUnlocks") {}
    HEADER_INLINE virtual ~IgmUnlockWidget() HEADER_EMPTY_BODY // slot +0x00 0x46868
};
SIZE_IS(IgmUnlockWidget, 0x14);
