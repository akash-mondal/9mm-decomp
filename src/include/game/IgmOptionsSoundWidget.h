#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmOptionsSoundWidget : MenuWidget {
    IgmOptionsSoundWidget() : MenuWidget("widgetSounds") {}
    HEADER_INLINE virtual ~IgmOptionsSoundWidget() HEADER_EMPTY_BODY // slot +0x00 0x46bc2
};
SIZE_IS(IgmOptionsSoundWidget, 0x14);
