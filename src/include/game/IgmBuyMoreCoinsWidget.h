#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmBuyMoreCoinsWidget : MenuWidget {
    IgmBuyMoreCoinsWidget() : MenuWidget("widgetGetmorecoins") {}
    HEADER_INLINE virtual ~IgmBuyMoreCoinsWidget() HEADER_EMPTY_BODY // slot +0x00 0x468b6
};
SIZE_IS(IgmBuyMoreCoinsWidget, 0x14);
