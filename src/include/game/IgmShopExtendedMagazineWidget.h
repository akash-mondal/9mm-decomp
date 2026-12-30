#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/MenuWidget.h"

// size 0x14
struct IgmShopExtendedMagazineWidget : MenuWidget {
    IgmShopExtendedMagazineWidget() : MenuWidget("widgetExtendetmags") {}
    HEADER_INLINE virtual ~IgmShopExtendedMagazineWidget() HEADER_EMPTY_BODY // slot +0x00 0x4655c
};
SIZE_IS(IgmShopExtendedMagazineWidget, 0x14);
