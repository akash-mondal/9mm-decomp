#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmOptionsWidget : MenuWidget {
    IgmOptionsWidget() : MenuWidget("widgetOptions") {}
    HEADER_INLINE virtual ~IgmOptionsWidget() HEADER_EMPTY_BODY // slot +0x00 0x46de4
};
SIZE_IS(IgmOptionsWidget, 0x14);
