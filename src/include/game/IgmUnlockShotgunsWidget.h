#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmUnlockShotgunsWidget : MenuWidget {
    IgmUnlockShotgunsWidget() : MenuWidget("widgetUnlocksshotguns") {}
    HEADER_INLINE virtual ~IgmUnlockShotgunsWidget() HEADER_EMPTY_BODY // slot +0x00 0x467cc
};
SIZE_IS(IgmUnlockShotgunsWidget, 0x14);
