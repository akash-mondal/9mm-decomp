#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmDisplayWidget : MenuWidget {
    IgmDisplayWidget() : MenuWidget("widgetIGMDisplay") {}
    HEADER_INLINE virtual ~IgmDisplayWidget() HEADER_EMPTY_BODY // slot +0x00 0x46472
};
SIZE_IS(IgmDisplayWidget, 0x14);
