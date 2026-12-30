#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmShopAmmoWidget : MenuWidget {
    IgmShopAmmoWidget() : MenuWidget("widgetAmmocategory") {}
    HEADER_INLINE virtual ~IgmShopAmmoWidget(); // slot +0x00 0x46694
};
SIZE_IS(IgmShopAmmoWidget, 0x14);
