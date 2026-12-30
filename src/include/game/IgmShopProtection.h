#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmShopProtection : MenuWidget {
    IgmShopProtection() : MenuWidget("widgetProtection") {}
    HEADER_INLINE virtual ~IgmShopProtection() HEADER_EMPTY_BODY // slot +0x00 0x46ad8
};
SIZE_IS(IgmShopProtection, 0x14);
