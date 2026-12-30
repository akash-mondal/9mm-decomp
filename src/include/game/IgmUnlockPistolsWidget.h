#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmUnlockPistolsWidget : MenuWidget {
    IgmUnlockPistolsWidget() : MenuWidget("widgetUnlockspistols") {}
    HEADER_INLINE virtual ~IgmUnlockPistolsWidget() HEADER_EMPTY_BODY // slot +0x00 0x4681a
};
SIZE_IS(IgmUnlockPistolsWidget, 0x14);
