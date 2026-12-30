#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmShopInfo : MenuWidget {
    IgmShopInfo() : MenuWidget("widgetShopinfo") {}
    HEADER_INLINE virtual ~IgmShopInfo() HEADER_EMPTY_BODY // slot +0x00 0x46b26
};
SIZE_IS(IgmShopInfo, 0x14);
