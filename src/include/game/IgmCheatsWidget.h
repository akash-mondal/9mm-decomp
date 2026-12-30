#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmCheatsWidget : MenuWidget {
    IgmCheatsWidget() : MenuWidget("widgetCheats") {}
    HEADER_INLINE virtual ~IgmCheatsWidget() HEADER_EMPTY_BODY // slot +0x00 0x46cfa
};
SIZE_IS(IgmCheatsWidget, 0x14);
