#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmRestartWidget : MenuWidget {
    IgmRestartWidget() : MenuWidget("widgetRestart") {}
    HEADER_INLINE virtual ~IgmRestartWidget() HEADER_EMPTY_BODY // slot +0x00 0x46d96
};
SIZE_IS(IgmRestartWidget, 0x14);
