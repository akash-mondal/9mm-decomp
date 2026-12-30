#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmDebugWidget : MenuWidget {
    IgmDebugWidget() : MenuWidget("widgetDebug") {}
    HEADER_INLINE virtual ~IgmDebugWidget() HEADER_EMPTY_BODY // slot +0x00 0x46d48
};
SIZE_IS(IgmDebugWidget, 0x14);
