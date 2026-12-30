#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmShopMenu : MenuWidget {
    IgmShopMenu() : MenuWidget("widgetShop") {}
    HEADER_INLINE virtual ~IgmShopMenu(); // slot +0x00 0x46b74
};
SIZE_IS(IgmShopMenu, 0x14);
