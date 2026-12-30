#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmControlsWidget : MenuWidget {
    IgmControlsWidget() : MenuWidget("widgetControls") {}
    HEADER_INLINE virtual ~IgmControlsWidget() HEADER_EMPTY_BODY // slot +0x00 0x46c5e
};
SIZE_IS(IgmControlsWidget, 0x14);
