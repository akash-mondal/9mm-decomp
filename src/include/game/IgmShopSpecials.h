#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmShopSpecials : MenuWidget {
    IgmShopSpecials() : MenuWidget("widgetSpecials") {}
    HEADER_INLINE virtual ~IgmShopSpecials() HEADER_EMPTY_BODY // slot +0x00 0x46a8a
};
SIZE_IS(IgmShopSpecials, 0x14);
